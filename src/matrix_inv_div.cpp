#include <stdexcept>

#include "Matrix.h"

#include <cmath>

Matrix Matrix::inverse() const {
	if (!isSquare()) {
		throw std::invalid_argument("Inverse requires a square matrix");
	}

	Matrix left = *this;
	Matrix right = Matrix::identity(rows_);

	for (int col = 0; col < rows_; ++col) {
		int pivotRow = col;
		for (int r = col + 1; r < rows_; ++r) {
			if (std::abs(left[r][col]) > std::abs(left[pivotRow][col])) {
				pivotRow = r;
			}
		}

		if (std::abs(left[pivotRow][col]) < PIVOT_EPS) {
			throw std::runtime_error("Matrix is singular");
		}

		if (pivotRow != col) {
			left.swapRows(col, pivotRow);
			right.swapRows(col, pivotRow);
		}

		const Complex invPivot = Complex(1.0, 0.0) / left[col][col];
		left.scaleRow(col, invPivot);
		right.scaleRow(col, invPivot);

		for (int r = 0; r < rows_; ++r) {
			if (r == col) {
				continue;
			}
			const Complex factor = -left[r][col];
			left.addScaledRow(r, col, factor);
			right.addScaledRow(r, col, factor);
		}
	}

	for (int r = 0; r < right.getRows(); ++r) {
		for (int c = 0; c < right.getCols(); ++c) {
			if (!std::isfinite(right[r][c].real()) || !std::isfinite(right[r][c].imag())) {
				throw std::runtime_error("Inverse produced a non-finite result");
			}
		}
	}

	return right;
}

Matrix Matrix::operator/(const Matrix& rhs) const {
	if (!rhs.isSquare()) {
		throw std::invalid_argument("Matrix divisor must be square");
	}
	if (!canMultiply(rhs)) {
		throw std::invalid_argument("Matrix dimensions are incompatible for division");
	}
	return (*this) * rhs.inverse();
}
