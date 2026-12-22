#include "Matrix.h"

#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <utility>

Matrix::Matrix(int rows, int cols, Complex init) : rows_(rows), cols_(cols) {
	if (rows < 1 || rows > MAX_DIM || cols < 1 || cols > MAX_DIM) {
		throw std::invalid_argument("Matrix dimensions must be between 1 and " + std::to_string(MAX_DIM));
	}
	if (!std::isfinite(init.real()) || !std::isfinite(init.imag())) {
		throw std::invalid_argument("Matrix initial value must be finite");
	}
	data_.assign(static_cast<std::size_t>(rows) * static_cast<std::size_t>(cols), init);
}

Matrix Matrix::identity(int n) {
	if (n < 1 || n > MAX_DIM) {
		throw std::invalid_argument("Identity matrix dimension must be between 1 and " + std::to_string(MAX_DIM));
	}
	Matrix id(n, n, Complex(0.0, 0.0));
	for (int i = 0; i < n; ++i) {
		id[i][i] = Complex(1.0, 0.0);
	}
	return id;
}

bool Matrix::isApproxEqual(const Matrix& other, double tol) const {
	if (!sameSize(other)) {
		return false;
	}
	if (tol < 0.0 || !std::isfinite(tol)) {
		throw std::invalid_argument("Tolerance must be a finite non-negative number");
	}
	for (int r = 0; r < rows_; ++r) {
		for (int c = 0; c < cols_; ++c) {
			if (std::abs((*this)[r][c] - other[r][c]) > tol) {
				return false;
			}
		}
	}
	return true;
}

void Matrix::swapRows(int r1, int r2) {
	if (r1 < 0 || r1 >= rows_ || r2 < 0 || r2 >= rows_) {
		throw std::out_of_range("Row index out of range in swapRows");
	}
	if (r1 == r2) {
		return;
	}
	Complex* row1 = (*this)[r1];
	Complex* row2 = (*this)[r2];
	for (int c = 0; c < cols_; ++c) {
		std::swap(row1[c], row2[c]);
	}
}

void Matrix::scaleRow(int r, Complex factor) {
	if (r < 0 || r >= rows_) {
		throw std::out_of_range("Row index out of range in scaleRow");
	}
	if (!std::isfinite(factor.real()) || !std::isfinite(factor.imag())) {
		throw std::runtime_error("Non-finite scale factor in scaleRow");
	}
	Complex* row = (*this)[r];
	for (int c = 0; c < cols_; ++c) {
		row[c] *= factor;
		if (!std::isfinite(row[c].real()) || !std::isfinite(row[c].imag())) {
			throw std::runtime_error("Overflow in scaleRow");
		}
	}
}

void Matrix::addScaledRow(int target, int src, Complex factor) {
	if (target < 0 || target >= rows_ || src < 0 || src >= rows_) {
		throw std::out_of_range("Row index out of range in addScaledRow");
	}
	if (!std::isfinite(factor.real()) || !std::isfinite(factor.imag())) {
		throw std::runtime_error("Non-finite factor in addScaledRow");
	}
	Complex* destRow = (*this)[target];
	const Complex* srcRow = (*this)[src];
	for (int c = 0; c < cols_; ++c) {
		destRow[c] += srcRow[c] * factor;
		if (!std::isfinite(destRow[c].real()) || !std::isfinite(destRow[c].imag())) {
			throw std::runtime_error("Overflow in addScaledRow");
		}
	}
}
