#include <cmath>
#include <stdexcept>
#include "Matrix.h"

Matrix Matrix::inverse() const {
	if (!isSquare()) {
		throw std::invalid_argument("Inverse requires a square matrix.");
	}

	// Making the Identity matrix
	Matrix rightMat = Matrix::identity(rows_);

	Matrix leftMat = *this;

	// Assignment and Check for singularity

	for (int i = 0; i < cols_; i++) {
		int maxRow = i;

		for (int j = i + 1; j < rows_; j++) {
			if (std::abs(leftMat.at(j, i)) > std::abs(leftMat.at(maxRow, i))) {
				maxRow = j;
			}
		}

		// Check if the pivot is too small or not finite

		double magCheck = std::abs(leftMat.at(maxRow, i));

		if (magCheck < PIVOT_EPS || !std::isfinite(magCheck)) {
			throw std::runtime_error("Matrix is singular or has a non-finite pivot.");
		}

		// Swap the max row with the current row

		leftMat.swapRows(maxRow, i);
		rightMat.swapRows(maxRow, i);

		Complex invPivot = Complex(1.0, 0.0) / leftMat.at(i, i);
		leftMat.scaleRow(i, invPivot);
		rightMat.scaleRow(i, invPivot);

		for (int row = 0; row < rows_; row++) {
			if (row != i) {
				Complex factor = -leftMat.at(row, i);
				leftMat.addScaledRow(row, i, factor);
				rightMat.addScaledRow(row, i, factor);
			}
		}
	}
	return rightMat;
}

Matrix Matrix::operator/(const Matrix& rhs) const {
	if (!rhs.isSquare() || !canMultiply(rhs)) {
		throw std::invalid_argument("Division requires a square right-hand matrix and compatible dimensions.");
	}

	return (*this) * rhs.inverse();
}
