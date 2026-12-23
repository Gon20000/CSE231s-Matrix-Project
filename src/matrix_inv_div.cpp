#include <cmath>
#include <stdexcept>
#include "Matrix.h"

Matrix Matrix::inverse() const {
	if (!isSquare()) {
		throw std::invalid_argument("Inverse requires a square matrix.");
	}

	// Making the Identity matrix
	Matrix RightMat = Matrix::identity(rows_);

	Matrix LeftMat = *this;

	// Assignment and Check for singularity

	for (int i = 0; i < cols_; i++) {
		int maxrow = i;

		for (int j = i + 1; j < rows_; j++) {
			if (std::abs(LeftMat.at(j, i)) > std::abs(LeftMat.at(maxrow, i))) {
				maxrow = j;
			}
		}

		// Check if the pivot is too small or not finite

		double magcheck = std::abs(LeftMat.at(maxrow, i));

		if (magcheck < PIVOT_EPS || !std::isfinite(magcheck)) {
			throw std::runtime_error("Matrix is singular or has a non-finite pivot.");
		}

		// Swap the max row with the current row

		LeftMat.swapRows(maxrow, i);
		RightMat.swapRows(maxrow, i);

		Complex invPivot = Complex(1.0, 0.0) / LeftMat.at(i, i);
		LeftMat.scaleRow(i, invPivot);
		RightMat.scaleRow(i, invPivot);

		for (int row = 0; row < rows_; row++)
			if (row != i) {
				Complex factor = -LeftMat.at(row, i);
				LeftMat.addScaledRow(row, i, factor);
				RightMat.addScaledRow(row, i, factor);
			}
	}
	return RightMat;
}

Matrix Matrix::operator/(const Matrix& rhs) const {
	if (!rhs.isSquare() || !canMultiply(rhs)) {
		throw std::invalid_argument(
		    "Division requires a square right-hand matrix and compatible dimensions.");
	}

	return operator*(rhs.inverse());
}
