---
name: Module Task
about: Assign a Matrix module implementation and standalone unit test
title: "[Task] Implement <module/method name>"
labels: ''
assignees: ''
---

## Target Files
- **Implementation:** `src/matrix_<module>.cpp`
- **Standalone Test:** `tests/test_<module>.cpp`

> Do not edit `src/Matrix.h` or other `src/matrix_*.cpp` files unless discussed first.

## Method Signature(s)
Copy the exact signatures already stubbed in `src/Matrix.h`:

```cpp
// Example:
// Matrix Matrix::transpose() const;
```

## Implementation & Algorithm Requirements
- **Expected behavior / algorithm:** <!-- e.g., O(n^3) Gaussian elimination with partial pivoting using std::abs() -->
- **Data & access rules:**
  - All elements are `Complex` (`std::complex<double>`).
  - Use `m[r][c]` for element access and `getRows()` / `getCols()` for dimensions.
  - Reuse shared helpers from `src/Matrix.h` where applicable (`isSquare()`, `sameSize()`, `canMultiply()`, `Matrix::identity()`, `PIVOT_EPS`, `swapRows()`, `scaleRow()`, `addScaledRow()`).
  - Do **not** round values during math calculations.

## Error Conditions (Must Throw)
Throw `std::invalid_argument` or `std::runtime_error` with a clear message (never print `"ERROR"` inside your method):
- [ ] <!-- e.g., Non-square matrix -->
- [ ] <!-- e.g., Dimension mismatch -->
- [ ] <!-- e.g., Singular matrix (std::abs(pivot) < PIVOT_EPS) -->

## Reference Test Cases
Include these in `tests/test_<module>.cpp` using `tests/test_utils.h` (compare matrices with `isApproxEqual()`):
1. **Real case:** Input `...` →     Expected `...`
2. **Complex case:** Input `...` → Expected `...`
3. **Edge case:** <!-- e.g., 1x1 matrix, identity, negative decimals -->
4. **Error cases (use `EXPECT_THROW`):**
   - Input `...` → throws
   - Input `...` → throws

## Verification
Build and run `tests/test_<module>.cpp` following [Quick Start](../README.md#quick-start).

## Definition of Done

- [ ] Stub `TODO` replaced in `src/matrix_<module>.cpp`
- [ ] Standalone `tests/test_<module>.cpp` runs and passes all cases (returns `0` on pass, `1` on fail)
- [ ] PR opened against `main` linking this issue (`Closes #<issue-number>`) with CI passing