# C++20 Matrix Calculator

A command-line **C++20 Matrix Calculator** supporting real and complex numbers (`std::complex<double>`) for matrices up to `100 × 100`.

## Supported Operations

Input is read directly from `stdin` (no interactive prompts). On any invalid input or math error, the program outputs exact `ERROR`.

| Operator | Input | Description |
| --- | --- | --- |
| `+` | Matrix A, `+`, Matrix B | Sum (`A + B`, same dimensions) |
| `-` | Matrix A, `-`, Matrix B | Difference (`A - B`, same dimensions) |
| `*` | Matrix A, `*`, Matrix B | Product (`A * B`, `cols(A) == rows(B)`) |
| `^` | Matrix A, `^`, integer `x >= 1` | Matrix power (`A^x`, square `A`) |
| `T` | Matrix A, `T` | Standard transpose (`A^T`, **not** conjugate transpose) |
| `D` | Matrix A, `D` | Determinant (square `A`) |
| `I` | Matrix A, `I` | Inverse (square, non-singular `A`) |
| `/` | Matrix A, `/`, Matrix B | Division (`A * B^-1`, square non-singular `B`, `cols(A) == rows(B)`) |

**Matrix format:** `[1 -2.5 3;4 5.25 6;7 8 9.12]` — single spaces between columns, `;` between rows, enclosed in `[` and `]`.

## Quick Start

### Option 1: GitHub Codespaces (Recommended — No Install Needed)
1. Click **Code → Codespaces → Create codespace on main**.
2. Everything (`git`, `g++`, `make`, `python3`, C/C++ VS Code extension) is pre-installed.

### Option 2: Windows (Local `g++`)
1. Install [Git for Windows](https://git-scm.com/download/win) (keep all default options).
2. Install MinGW (`g++`) via WinGet in PowerShell, then restart VS Code:
```powershell
winget install -e --id BrechtSanders.WinLibs.POSIX.UCRT
```
3. Build and run your own unit test (replace `test_transpose` with your assigned test file):
```powershell
g++ -std=c++20 -Wall -Wextra tests/test_transpose.cpp src/matrix_*.cpp -o test_transpose.exe
.\test_transpose.exe
```
4. Build the main program and run all unit tests (once all modules are implemented):
```bat
build.bat
```

### Option 3: Linux / macOS / Codespaces
```bash
# Build main app
make

# Build & run all unit tests
make tests

# Run a single unit test directly
g++ -std=c++20 -Wall -Wextra tests/test_transpose.cpp src/matrix_*.cpp -o test_transpose && ./test_transpose

# Run integration tests in tests/cases/ -> generates tests/test_results.md
make run-cases

# Clean build artifacts
make clean
```

## Project Structure

```text
src/
├── Matrix.h              # Shared class contract & constants
├── matrix_core.cpp       # Constructor, identity, isApproxEqual, row helpers
├── matrix_io.cpp         # Complex parsing, fromString, formatting, toString
├── matrix_basic.cpp      # +=, -=, +, -
├── matrix_transpose.cpp  # transpose()
├── matrix_mul_pow.cpp    # *, power()
├── matrix_det.cpp        # determinant()
├── matrix_inv_div.cpp    # inverse(), /
└── main.cpp              # Stdin reader, dispatcher, single try/catch -> ERROR
tests/
├── test_utils.h          # Lightweight EXPECT_TRUE / EXPECT_EQ / EXPECT_THROW
├── test_*.cpp            # Standalone unit tests (one main() each)
├── cases/                # Integration test inputs & expected outputs
└── run_tests.py          # Runs matrix against tests/cases/
```

## Team Workflow (VS Code Source Control)

1. Open your assigned **GitHub Issue** for your exact files, signatures, and test cases.
2. Switch to your ready-made branch from the bottom-left corner of VS Code.
3. Edit **only** your assigned `src/matrix_<module>.cpp` and `tests/test_<module>.cpp`.
4. Commit and push using VS Code's **Source Control** panel.
5. Open a **Pull Request** to `main`, link your issue with `Closes #<issue-number>`, fill out the checklist, and wait for CI (green check) and lead review.