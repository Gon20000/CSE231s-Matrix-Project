#include "Matrix.h"

#include <stdexcept>

// TODO (Mul/Pow Owner):
// - operator*: Check canMultiply(rhs), compute standard O(n^3) matrix product, check std::isfinite.
// - power(exp): Check isSquare() and exp >= 1, compute A^exp using O(n^3 log k) binary exponentiation
//   starting from Matrix::identity(rows_).

Matrix Matrix::operator*(const Matrix& /*rhs*/) const {
    throw std::logic_error("TODO: Matrix::operator*");
}

Matrix Matrix::power(int /*exp*/) const {
    throw std::logic_error("TODO: Matrix::power");
}
