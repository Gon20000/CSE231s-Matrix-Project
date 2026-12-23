#include "Matrix.h"

#include <stdexcept>

#include <cmath>
#include <complex>
// TODO (Mul/Pow Owner):
// - operator*: Check canMultiply(rhs), compute standard O(n^3) matrix product, check std::isfinite.
// - power(exp): Check isSquare() and exp >= 1, compute A^exp using O(n^3 log k) binary exponentiation
//   starting from Matrix::identity(rows_).

// multiplication operation implementation
Matrix Matrix::operator*(const Matrix& rhs) const {
	if (!canMultiply(rhs)) {
		throw std::invalid_argument("Matrix multiplication dimension mismatch: lhs cols must equal rhs rows.");
	}

	const int lhsRows = getRows();
	const int lhsCols = getCols();
	const int rhsCols = rhs.getCols();

	Matrix result(lhsRows, rhsCols);

	for (int i = 0; i < lhsRows; ++i) {
		for (int j = 0; j < rhsCols; ++j) {
			std::complex<double> sum(0.0, 0.0);
			for (int k = 0; k < lhsCols; ++k) {
				sum += (*this)[i][k] * rhs[k][j];
			}

			if (!std::isfinite(sum.real()) || !std::isfinite(sum.imag())) {
				throw std::runtime_error("Matrix multiplication overflow: result contains non-finite value (inf/nan).");
			}

			result[i][j] = sum;
		}
	}

	return result;
}

// binary exponentiation
Matrix Matrix::power(int exp) const {
	if (!isSquare()) {
		throw std::invalid_argument("Matrix power requires a square matrix.");
	}
	if (exp < 1) {
		throw std::invalid_argument("Matrix power exponent must be >= 1.");
	}

	Matrix result = Matrix::identity(getRows());
	Matrix base = *this;

	while (exp > 0) {
		if (exp % 2 == 1) {
			result = result * base;
		}
		exp /= 2;
		if (exp > 0) {
			base = base * base;
		}
	}

	return result;
}
