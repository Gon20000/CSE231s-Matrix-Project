#pragma once

#include <complex>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using Complex = std::complex<double>;

constexpr int MAX_DIM = 100;
constexpr double PIVOT_EPS = 1e-9;
constexpr double PRINT_EPS = 1e-6;
constexpr int PRINT_PRECISION = 4;

class Matrix {
private:
	int rows_;
	int cols_;
	std::vector<Complex> data_;

	void swapRows(int r1, int r2);
	void scaleRow(int r, Complex factor);
	void addScaledRow(int target, int src, Complex factor);

public:
	Matrix(int rows, int cols, Complex init = Complex(0.0, 0.0));
	static Matrix identity(int n);
	static Matrix fromString(const std::string& s);

	int getRows() const { return rows_; }
	int getCols() const { return cols_; }

	Complex* operator[](int r) {
		if (r < 0 || r >= rows_) {
			throw std::out_of_range("Row out of range");
		}
		return &data_[static_cast<std::size_t>(r) * cols_];
	}

	const Complex* operator[](int r) const {
		if (r < 0 || r >= rows_) {
			throw std::out_of_range("Row out of range");
		}
		return &data_[static_cast<std::size_t>(r) * cols_];
	}

	Complex& at(int r, int c) {
		if (r < 0 || r >= rows_ || c < 0 || c >= cols_) {
			throw std::out_of_range("Matrix index out of range");
		}
		return data_[static_cast<std::size_t>(r) * cols_ + c];
	}

	const Complex& at(int r, int c) const {
		if (r < 0 || r >= rows_ || c < 0 || c >= cols_) {
			throw std::out_of_range("Matrix index out of range");
		}
		return data_[static_cast<std::size_t>(r) * cols_ + c];
	}

	bool isSquare() const { return rows_ == cols_; }
	bool sameSize(const Matrix& other) const { return rows_ == other.rows_ && cols_ == other.cols_; }
	bool canMultiply(const Matrix& other) const { return cols_ == other.rows_; }
	bool isApproxEqual(const Matrix& other, double tol = PIVOT_EPS) const;

	// matrix_basic.cpp
	Matrix& operator+=(const Matrix& rhs);
	Matrix& operator-=(const Matrix& rhs);
	Matrix operator+(const Matrix& rhs) const;
	Matrix operator-(const Matrix& rhs) const;

	// matrix_transpose.cpp
	Matrix transpose() const;

	// matrix_mul_pow.cpp
	Matrix operator*(const Matrix& rhs) const;
	Matrix power(int exp) const;

	// matrix_det.cpp & matrix_inv_div.cpp
	Complex determinant() const;
	Matrix inverse() const;
	Matrix operator/(const Matrix& rhs) const;

	// matrix_io.cpp
	std::string toString() const;
	void beautyPrint(std::ostream& out = std::cout) const;
};

Complex parseComplex(const std::string& token);
std::string formatDouble(double val);
std::string formatComplex(Complex val);
