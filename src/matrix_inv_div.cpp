#include <cmath>
#include <stdexcept>
#include "Matrix.h"

// TODO (Inverse/Div Owner):
// - inverse(): Check isSquare(), perform O(n^3) Gauss-Jordan elimination on [A | I]
//   with partial pivoting using swapRows(), scaleRow(), addScaledRow().
//   Throw std::runtime_error if std::abs(pivot) < PIVOT_EPS (singular) or non-finite result.
// - operator/: Check rhs.isSquare() and canMultiply(rhs), return (*this) * rhs.inverse().

Matrix Matrix::inverse() const {
	if (!isSquare()) {
		throw std::logic_error("دخل مربع ياخويا");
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
			throw std::runtime_error("مصفوفة مفردة ياخويا");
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
		    "ليه كده ياخويا؟ المصفوفة التانية لازم تكون مربعة و لازم يكون عدد الاعمدة بتاعتي يساوي عدد الصفوف بتاعتها");
	}

	return operator*(rhs.inverse());
}
