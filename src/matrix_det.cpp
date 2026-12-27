
#include "Matrix.h"

#include <cmath>
#include <stdexcept>

Complex Matrix::determinant() const {
	if (!isSquare()) {
		throw std::invalid_argument("Determinant requires a square matrix");
	}

	Matrix m = *this;
	Complex det(1.0, 0.0);

	// loop that goes stays at 1 column and checks for all the elements under it , if it sees an element bigger than
	// the first one [col][col] we say that the pivot row is that row and we swap , after swapping we should do the
	// row operations
	for (int col = 0; col < cols_; ++col) {
		double pivotMagnitude = std::abs(m[col][col]);
		if (!std::isfinite(pivotMagnitude)) {
			throw std::runtime_error("Non-finite pivot in determinant");
		}
		int pivotRow = col;

		for (int row = col + 1; row < rows_; ++row) {
			double currentMagnitude = std::abs(m[row][col]);
			if (!std::isfinite(currentMagnitude)) {
				throw std::runtime_error("Non-finite value in determinant");
			}
			if (currentMagnitude > pivotMagnitude) {
				pivotMagnitude = currentMagnitude;
				pivotRow = row;
			}
		}

		if (pivotMagnitude < PIVOT_EPS) {
			return Complex(0.0, 0.0);
		}

		if (pivotRow != col) {
			m.swapRows(pivotRow, col);
			det = -det;
		}

		det *= m[col][col];
		if (!std::isfinite(det.real()) || !std::isfinite(det.imag())) {
			throw std::runtime_error("Determinant overflow");
		}

		for (int row = col + 1; row < rows_; ++row) {
			if (m[row][col] == Complex(0.0, 0.0)) {
				continue;
			}
			Complex factor = -m[row][col] / m[col][col];
			if (!std::isfinite(factor.real()) || !std::isfinite(factor.imag())) {
				throw std::runtime_error("Non-finite elimination factor in determinant");
			}
			m.addScaledRow(row, col, factor);
		}
	}

	return det;
}