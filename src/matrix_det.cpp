
#include <cmath>
#include <stdexcept>
#include "Matrix.h"

// TODO (Determinant Owner):
// - determinant(): Check isSquare(), compute O(n^3) Gaussian elimination on a copy of *this
//   with partial pivoting (max std::abs(val)), tracking row-swap sign parity via swapRows()
//   and elimination via addScaledRow(). Return 0 if pivot < PIVOT_EPS. Check std::isfinite.

Complex Matrix::determinant() const {
	if (!isSquare()) {
		throw std::invalid_argument("Determinant requires a square matrix");
	} else {
		Matrix m = *this;
		double pivot_magnitude = 0;
		double current_magnitude = 0;
		int sign = 1;
		int row = 0;
		Complex det = Complex(1, 0);

		// loop that goes stays at 1 column and checks for all the elements under it , if it sees an element bigger than
		// the first one [col][col] we say that the pivot row is that row and we swap , after swapping we should do the
		// row operations

		for (int col = 0; col < cols_; col++) {
			pivot_magnitude = std::abs(m[col][col]);
			int pivot_row = col;

			for (row = col + 1; row < rows_; row++) {
				current_magnitude = std::abs(m[row][col]);

				if (current_magnitude > pivot_magnitude) {
					pivot_magnitude = current_magnitude;
					pivot_row = row;
				}
			}
			if (pivot_row != col) {
				m.swapRows(pivot_row, col);
				sign *= -1;
			}

			if (pivot_magnitude < PIVOT_EPS || !std::isfinite(pivot_magnitude)) {
				return Complex(0, 0);
			}

			det *= m[col][col];
			if (!std::isfinite(det.real()) || !std::isfinite(det.imag())) {
				return Complex(0, 0);
			}

			for (row = col + 1; row < rows_; row++) {
				// matrix [target] = matrix [target] + matrix [src] * factor *(-1)

				Complex factor = (((m[row][col])) / (m[col][col]) * Complex(-1, 0));
				if (!std::isfinite(factor.real()) || !std::isfinite(factor.imag())) {
					return Complex(0, 0);
				}

				m.addScaledRow(row, col, factor);
			}
		}
		return det * Complex(sign, 0);
	}
}
