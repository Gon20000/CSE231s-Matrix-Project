#include "Matrix.h"

#include <cmath>
#include <stdexcept>

Matrix& Matrix::operator+=(const Matrix& rhs) {
	if (!sameSize(rhs)) {
		throw std::invalid_argument("Matrices are not the same size");
	}
	for (int i = 0; i < rows_; i++) {
		for (int j = 0; j < cols_; j++) {
			(*this)[i][j] += rhs.at(i, j);
			if (!std::isfinite((*this)[i][j].real()) || !std::isfinite((*this)[i][j].imag())) {
				throw std::runtime_error("Result is not finite");
			}
		}
	}
	return *this;
}

Matrix& Matrix::operator-=(const Matrix& rhs) {
	if (!sameSize(rhs)) {
		throw std::invalid_argument("Matrices are not the same size");
	}
	for (int i = 0; i < rows_; i++) {
		for (int j = 0; j < cols_; j++) {
			(*this)[i][j] -= rhs.at(i, j);
			if (!std::isfinite((*this)[i][j].real()) || !std::isfinite((*this)[i][j].imag())) {
				throw std::runtime_error("Result is not finite");
			}
		}
	}
	return *this;
}

Matrix Matrix::operator+(const Matrix& rhs) const {
	Matrix result = *this;
	result += rhs;
	return result;
}

Matrix Matrix::operator-(const Matrix& rhs) const {
	Matrix result = *this;
	result -= rhs;
	return result;
}
