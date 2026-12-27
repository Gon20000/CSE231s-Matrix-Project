#!/usr/bin/env python3
"""Run integration test cases in tests/cases/ against the compiled matrix binary."""

from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
CASES_DIR = Path(__file__).resolve().parent / "cases"
RESULTS_MD = Path(__file__).resolve().parent / "test_results.md"


def find_binary() -> Path:
    candidates = [ROOT / "matrix", ROOT / "matrix.exe"]
    for c in candidates:
        if c.exists():
            return c
    print("Error: matrix binary not found. Build it first (make or build.bat).", file=sys.stderr)
    sys.exit(2)


def main() -> int:
    binary = find_binary()
    inputs = sorted(CASES_DIR.glob("*_input.txt"))
    if not inputs:
        print(f"No *_input.txt files found in {CASES_DIR}", file=sys.stderr)
        return 1

    rows = []
    passed = 0
    failed = 0

    for inp_path in inputs:
        case_id = inp_path.name.replace("_input.txt", "")
        exp_path = CASES_DIR / f"{case_id}_expected.txt"
        if not exp_path.exists():
            print(f"[SKIP] Missing expected file for {case_id}", file=sys.stderr)
            continue

        inp_text = inp_path.read_text(encoding="utf-8")
        expected = exp_path.read_text(encoding="utf-8").strip()

        proc = subprocess.run(
            [str(binary)],
            input=inp_text,
            text=True,
            capture_output=True,
            timeout=10,
        )
        actual = proc.stdout.strip()
        ok = (proc.returncode == 0) and (actual == expected)
        status = "PASS" if ok else "FAIL"
        if ok:
            passed += 1
        else:
            failed += 1

        safe_exp = expected.replace("|", "\\|")
        safe_act = actual.replace("|", "\\|")
        rows.append(f"| `{case_id}` | {status} | `{safe_exp}` | `{safe_act}` |")
        print(f"[{status}] {case_id}: expected={expected!r} actual={actual!r}")

    md_lines = [
        "# Integration Test Results",
        "",
        f"**Summary:** {passed} passed, {failed} failed ({passed + failed} total)",
        "",
        "| Case | Status | Expected | Actual |",
        "| --- | --- | --- | --- |",
        *rows,
        "",
    ]
    RESULTS_MD.write_text("\n".join(md_lines), encoding="utf-8")
    print(f"\nWrote {RESULTS_MD}")
    return 0 if failed == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
