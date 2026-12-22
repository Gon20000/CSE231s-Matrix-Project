#include <stdexcept>

#include "Matrix.h"

// TODO (Basic Ops Owner):
// - operator+=: Check sameSize(rhs), add element-wise, check std::isfinite on results.
// - operator-=: Check sameSize(rhs), subtract element-wise, check std::isfinite on results.
// - operator+: Copy *this, apply += rhs, return copy.
// - operator-: Copy *this, apply -= rhs, return copy.

Matrix& Matrix::operator+=(const Matrix& /*rhs*/) {
    throw std::logic_error("TODO: Matrix::operator+=");
}

Matrix& Matrix::operator-=(const Matrix& /*rhs*/) {
    throw std::logic_error("TODO: Matrix::operator-=");
}

Matrix Matrix::operator+(const Matrix& /*rhs*/) const {
    throw std::logic_error("TODO: Matrix::operator+");
}

Matrix Matrix::operator-(const Matrix& /*rhs*/) const {
    throw std::logic_error("TODO: Matrix::operator-");
}
