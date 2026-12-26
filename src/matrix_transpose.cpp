#include <stdexcept>
#include "Matrix.h"

// TODO (Transpose Owner):
// - transpose(): Return a new Matrix(cols_, rows_) where result[c][r] = (*this)[r][c].
//   Standard transpose only (do NOT conjugate complex values).

Matrix Matrix::transpose() const {
	Matrix result(cols_, rows_);

	for (int r = 0; r < rows_; r++) {
		for (int c = 0; c < cols_; c++) {
			result[c][r] = (*this)[r][c];
		}
	}

	return result;
}