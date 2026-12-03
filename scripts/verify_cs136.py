#!/usr/bin/env python3
"""Persistent course verifier for cs136-c-learning.

Checks:
1. 80-character line limit on every .c and .h file (including scripts/).
2. Zero em/en dashes, prose double hyphens (ignoring inline `code`), and
   flagged AI cliché patterns in all markdown prose and .sh/.c/.h/.rkt files.
3. Internal markdown link integrity across root and unit docs.
4. Verbatim match between c/h/racket fences in root docs, unit READMEs,
   lesson markdowns, and answers.md against verified unit source files.
5. Makefile cross-check: every main-containing unit .c and every .h appears
   in Makefile prerequisites/rules.
6. Unit 00 Racket ASL execution + check-expect test-engine suite (if racket
   is installed on PATH).
7. Strict C99 + ASan/UBSan compilation and execution (with native LeakSanitizer
   under `setarch -R` on Linux/WSL plus gcc `--wrap` leak_guard cross-check),
   cleaning up every temporary build artifact automatically.
"""

import os
import platform
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

DEFAULT_ROOT = Path(__file__).resolve().parent.parent

AI_WORDS = [
    r"\bdelve\b", r"\bshowcase\b", r"\btestament\b", r"\bpivotal\b",
    r"\bvibrant\b", r"\bboasts\b", r"\bnestled\b", r"\bunderscore\b",
    r"\btapestry\b", r"\bintricate\b", r"\binterplay\b", r"\bserves as\b",
    r"\bstands as\b", r"\bcrucial\b", r"\bseamless\b", r"\brobust\b",
    r"\bcomprehensive\b", r"\bempower\b", r"\blet's dive\b",
    r"\bhere's what\b", r"\bin this section\b", r"\bwe'll explore\b",
    r"\bwithout further ado\b", r"\bi hope this\b", r"\blet me know\b",
    r"\bhonestly\?", r"\breal talk\b", r"\bactually\b",
    r"\bnot just\b", r"\bat its core\b", r"\bwhat really matters\b",
    r"\bfundamentally\b",
]
AI_RE = re.compile("|".join(AI_WORDS), re.IGNORECASE)
DASH_RE = re.compile("[\u2014\u2013]")
DOUBLE_HYPHEN_RE = re.compile(r"(?:^|\s)--(?:\s|$)")
INLINE_CODE_RE = re.compile(r"`[^`]+`")
MD_LINK_RE = re.compile(r"\[[^\]]+\]\(([^)#]+)(?:#[^)]*)?\)")


def get_fences(md_path, langs=("c", "h", "racket")):
    lines = md_path.read_text(encoding="utf-8").splitlines()
    in_f = False
    fence_tok = ""
    fence_start = 0
    lang = None
    cur = []
    out = []
    for idx, ln in enumerate(lines, 1):
        stripped = ln.lstrip()
        if not in_f:
            if stripped.startswith("```") or stripped.startswith("~~~"):
                fence_tok = stripped[:3]
                fence_start = idx
                lang = stripped[3:].strip()
                in_f = True
                cur = []
            continue
        if stripped.startswith(fence_tok):
            if lang in langs:
                out.append((lang, fence_start + 1, cur))
            in_f = False
            cur = []
        else:
            cur.append(ln)
    if in_f and lang in langs:
        out.append((lang, fence_start + 1, cur))
    return out


def check_links(md_path, root_dir):
    errs = 0
    lines = md_path.read_text(encoding="utf-8").splitlines()
    in_f = False
    fence_tok = ""
    for i, ln in enumerate(lines, 1):
        stripped = ln.lstrip()
        if not in_f and (stripped.startswith("```") or stripped.startswith("~~~")):
            fence_tok = stripped[:3]
            in_f = True
            continue
        if in_f and stripped.startswith(fence_tok):
            in_f = False
            continue
        if in_f:
            continue
        for m in MD_LINK_RE.finditer(ln):
            target = m.group(1).strip()
            if target.startswith(("http://", "https://", "mailto:")):
                continue
            resolved = (md_path.parent / target).resolve()
            if not resolved.exists():
                rel = md_path.relative_to(root_dir)
                print(f"  [LINK] {rel}:{i} -> missing '{target}'")
                errs += 1
    return errs


def check_text_hygiene(path, root_dir):
    errs = 0
    rel = path.relative_to(root_dir)
    lines = path.read_text(encoding="utf-8").splitlines()
    for i, ln in enumerate(lines, 1):
        if DASH_RE.search(ln):
            print(f"  [DASH] {rel}:{i}: {ln[:80]}")
            errs += 1
    if path.suffix in (".c", ".h"):
        for i, ln in enumerate(lines, 1):
            if len(ln) > 80:
                print(f"  [>80]  {rel}:{i} ({len(ln)} chars): {ln}")
                errs += 1
    if path.suffix == ".md":
        in_f = False
        fence_tok = ""
        fence_start = 0
        for i, ln in enumerate(lines, 1):
            stripped = ln.lstrip()
            if not in_f and (stripped.startswith("```") or stripped.startswith("~~~")):
                fence_tok = stripped[:3]
                fence_start = i
                in_f = True
                continue
            if in_f and stripped.startswith(fence_tok):
                in_f = False
                continue
            if not in_f:
                prose = INLINE_CODE_RE.sub("", ln)
                if DOUBLE_HYPHEN_RE.search(prose):
                    print(f"  [HYPH] {rel}:{i}: {ln.strip()[:80]}")
                    errs += 1
                m = AI_RE.search(prose)
                if m:
                    print(f"  [AI]   {rel}:{i} ({m.group(0)}): {ln.strip()[:80]}")
                    errs += 1
        if in_f:
            print(f"  [FENCE] {rel}:{fence_start} unterminated code fence")
            errs += 1
        errs += check_links(path, root_dir)
    return errs


def verify_makefile_coverage(root_dir):
    errs = 0
    mk = root_dir / "Makefile"
    if not mk.exists():
        print("  [MAKE] Makefile missing")
        return 1
    mk_txt = mk.read_text(encoding="utf-8")
    for c_path in sorted(root_dir.glob("[01][0-9]-*/*.c")):
        rel = c_path.relative_to(root_dir).as_posix()
        if rel not in mk_txt:
            print(f"  [MAKE] missing .c source in Makefile: {rel}")
            errs += 1
    for h_path in sorted(root_dir.glob("[01][0-9]-*/*.h")):
        rel = h_path.relative_to(root_dir).as_posix()
        if rel not in mk_txt:
            print(f"  [MAKE] missing .h prerequisite in Makefile: {rel}")
            errs += 1
    return errs


def main():
    args = sys.argv[1:]
    root = (
        Path(args[0]).resolve()
        if args and (Path(args[0]) / "Makefile").exists()
        else DEFAULT_ROOT
    )
    if args and root == Path(args[0]).resolve():
        args = args[1:]

    if args:
        for u in args:
            if not (root / u).is_dir():
                print(f"ERROR: unknown unit directory '{u}' under {root}", file=sys.stderr)
                sys.exit(2)
        units = args
    else:
        units = [d.name for d in sorted(root.glob("[01][0-9]-*"))]

    cc = shutil.which("clang") or shutil.which("gcc")
    if not cc:
        print("ERROR: neither clang nor gcc found on PATH", file=sys.stderr)
        sys.exit(2)

    is_win = platform.system() == "Windows"
    has_racket = shutil.which("racket") is not None
    setarch_bin = None if is_win else shutil.which("setarch")
    arch = platform.machine()
    leak_guard = root / "scripts" / "leak_guard.c"

    errors = 0
    print(f"Root: {root} | CC: {cc} | OS: {platform.system()} | Racket: {has_racket}")

    # Collect ALL unit source files for verbatim fence verification (root + units)
    all_src_lines = {}
    for udir in sorted(root.glob("[01][0-9]-*")):
        for sf in sorted(udir.iterdir()):
            if sf.suffix in (".c", ".h", ".rkt"):
                all_src_lines[sf.relative_to(root).as_posix()] = sf.read_text(
                    encoding="utf-8"
                ).splitlines()

    # Check root docs + scripts + Makefile coverage
    for rf in sorted(root.glob("*.md")):
        errors += check_text_hygiene(rf, root)
        for lang, start_ln, block in get_fences(rf):
            found = any(
                slines[k:k + len(block)] == block
                for slines in all_src_lines.values()
                for k in range(len(slines) - len(block) + 1)
            )
            if not found:
                print(f"  [FENCE] {rf.name}:{start_ln} ({lang}) not verbatim: {block[0][:60]}")
                errors += 1

    if (root / "scripts").is_dir():
        for sf in sorted((root / "scripts").iterdir()):
            if sf.is_file() and sf.suffix in (".c", ".h", ".md", ".sh"):
                errors += check_text_hygiene(sf, root)

    errors += verify_makefile_coverage(root)

    with tempfile.TemporaryDirectory(prefix="cs136_verify_") as tmpdir:
        for uname in units:
            udir = root / uname
            print(f"=== Verifying {uname} ===")
            for f in sorted(udir.iterdir()):
                if f.is_file() and f.suffix in (".md", ".c", ".h", ".rkt", ".sh"):
                    errors += check_text_hygiene(f, root)

            unit_src_files = {
                sf.name: sf.read_text(encoding="utf-8").splitlines()
                for sf in sorted(udir.iterdir())
                if sf.suffix in (".c", ".h", ".rkt")
            }
            for md in sorted(udir.glob("*.md")):
                if md.name == "assignments.md":
                    continue
                for lang, start_ln, block in get_fences(md):
                    found = any(
                        slines[k:k + len(block)] == block
                        for slines in unit_src_files.values()
                        for k in range(len(slines) - len(block) + 1)
                    )
                    if not found:
                        print(f"  [FENCE] {md.name}:{start_ln} ({lang}) not verbatim: {block[0][:60]}")
                        errors += 1

            for rkt in sorted(udir.glob("*.rkt")):
                if not has_racket:
                    print(f"  [RKT SKIP] {rkt.name} (racket not installed)")
                    continue
                # Single-pass execution: instantiates module AND runs ASL check-expects
                rkt_pos = rkt.resolve().as_posix()
                cmd = (
                    f'(require test-engine/racket-tests) '
                    f'(dynamic-require (string->path "{rkt_pos}") #f) '
                    f'(test)'
                )
                r = subprocess.run(["racket", "-e", cmd], capture_output=True, text=True)
                out_low = r.stdout.lower()
                passed_ok = (
                    r.returncode == 0
                    and ("passed!" in out_low)
                    and ("failed" not in out_low)
                    and ("0 tests passed" not in out_low)
                )
                if not passed_ok:
                    print(f"  [RKT FAIL] {rkt.name} (rc={r.returncode})")
                    if r.stdout.strip():
                        print("    STDOUT:", r.stdout.strip()[:400])
                    if r.stderr.strip():
                        print("    STDERR:", r.stderr.strip()[:400])
                    errors += 1
                else:
                    summary = r.stdout.strip().splitlines()[-1]
                    print(f"  [RKT OK]   {rkt.name} ({summary})")

            c_files = sorted(udir.glob("*.c"))
            mains = [c for c in c_files if "int main(" in c.read_text(encoding="utf-8")]
            libs = [c for c in c_files if "int main(" not in c.read_text(encoding="utf-8")]
            for mc in mains:
                mc_txt = mc.read_text(encoding="utf-8")
                needed_libs = [
                    str(lb) for lb in libs
                    if f'"{lb.stem}.h"' in mc_txt or f"{lb.stem}.h" in mc_txt
                ]
                srcs = [str(mc)] + needed_libs
                ext = ".exe" if is_win else ""
                exe = os.path.join(tmpdir, f"{uname}_{mc.stem}{ext}")
                cmd = [
                    cc, "-std=c99", "-Wall", "-Wextra", "-Werror", "-pedantic",
                    "-g", "-fsanitize=address,undefined"
                ] + srcs + ([] if is_win else ["-lm"]) + ["-o", exe]
                rc = subprocess.run(cmd, capture_output=True, text=True)
                if rc.returncode != 0:
                    print(f"  [C COMPILE FAIL] {mc.name}: {rc.stderr}")
                    errors += 1
                    continue

                run_cmd = [setarch_bin, arch, "-R", exe] if setarch_bin else [exe]
                rr = subprocess.run(run_cmd, capture_output=True, text=True)
                if rr.returncode != 0:
                    print(f"  [C RUN FAIL] {mc.name}: {rr.stderr}")
                    errors += 1
                    continue

                leak_note = "+ASan+UBSan"
                if not is_win:
                    leak_note = "+ASan+LSan+UBSan" if setarch_bin else "+ASan+UBSan"
                    if "gcc" in Path(cc).name and leak_guard.exists():
                        exe_lg = exe + "_lg"
                        lg_cmd = [
                            cc, "-std=c99", "-Wall", "-Wextra", "-Werror", "-pedantic",
                            str(leak_guard)
                        ] + srcs + [
                            "-lm",
                            "-Wl,--wrap=malloc,--wrap=calloc,--wrap=realloc,--wrap=free",
                            "-o", exe_lg
                        ]
                        rlgc = subprocess.run(lg_cmd, capture_output=True, text=True)
                        if rlgc.returncode != 0:
                            print(f"  [LEAK_GUARD COMPILE FAIL] {mc.name}: {rlgc.stderr}")
                            errors += 1
                            continue
                        rlgr = subprocess.run([exe_lg], capture_output=True, text=True)
                        if rlgr.returncode != 0:
                            print(f"  [LEAK FAIL] {mc.name}: {rlgr.stderr}")
                            errors += 1
                            continue
                        leak_note += "+0leak"

                last_line = rr.stdout.strip().splitlines()[-1] if rr.stdout.strip() else ""
                print(f"  [C OK {leak_note}] {mc.name} ({last_line})")

    print(f"\nTotal errors: {errors}")
    sys.exit(1 if errors else 0)


if __name__ == "__main__":
    main()
