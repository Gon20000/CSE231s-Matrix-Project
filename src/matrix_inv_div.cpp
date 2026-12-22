#include <stdexcept>

#include "Matrix.h"

// TODO (Inverse/Div Owner):
// - inverse(): Check isSquare(), perform O(n^3) Gauss-Jordan elimination on [A | I]
//   with partial pivoting using swapRows(), scaleRow(), addScaledRow().
//   Throw std::runtime_error if std::abs(pivot) < PIVOT_EPS (singular) or non-finite result.
// - operator/: Check rhs.isSquare() and canMultiply(rhs), return (*this) * rhs.inverse().

Matrix Matrix::inverse() const {
    throw std::logic_error("TODO: Matrix::inverse");
}

Matrix Matrix::operator/(const Matrix& /*rhs*/) const {
    throw std::logic_error("TODO: Matrix::operator/");
}
