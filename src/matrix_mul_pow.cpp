#include "Matrix.h"

#include <cmath>
#include <stdexcept>

// TODO (Mul/Pow Owner):
// - power(exp): Check isSquare() and exp >= 1, compute A^exp using O(n^3 log k) binary exponentiation
//   starting from Matrix::identity(rows_).

Matrix Matrix::operator*(const Matrix& rhs) const {
    if (!canMultiply(rhs)) {
        throw std::invalid_argument("Matrix dimensions are incompatible for multiplication");
    }

    Matrix result(rows_, rhs.getCols());
    for (int r = 0; r < rows_; ++r) {
        for (int c = 0; c < rhs.getCols(); ++c) {
            Complex sum(0.0, 0.0);
            for (int k = 0; k < cols_; ++k) {
                sum += (*this)[r][k] * rhs[k][c];
            }
            if (!std::isfinite(sum.real()) || !std::isfinite(sum.imag())) {
                throw std::runtime_error("Matrix multiplication produced a non-finite result");
            }
            result[r][c] = sum;
        }
    }
    return result;
}

Matrix Matrix::power(int /*exp*/) const {
    throw std::logic_error("TODO: Matrix::power");
}
