#include "Matrix.h"

Matrix Matrix::transpose() const {
	Matrix result(cols_, rows_);

	for (int r = 0; r < rows_; r++) {
		for (int c = 0; c < cols_; c++) {
			result[c][r] = (*this)[r][c];
		}
	}

	return result;
}