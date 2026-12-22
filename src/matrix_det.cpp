#include <stdexcept>

#include "Matrix.h"

// TODO (Determinant Owner):
// - determinant(): Check isSquare(), compute O(n^3) Gaussian elimination on a copy of *this
//   with partial pivoting (max std::abs(val)), tracking row-swap sign parity via swapRows()
//   and elimination via addScaledRow(). Return 0 if pivot < PIVOT_EPS. Check std::isfinite.

Complex Matrix::determinant() const {
    throw std::logic_error("TODO: Matrix::determinant");
}
