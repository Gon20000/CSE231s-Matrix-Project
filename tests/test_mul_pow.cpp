#include "../src/Matrix.h"
#include "test_utils.h"

#include <complex>
#include <stdexcept>

int main() {
	// 1. Real cases
	Matrix a(2, 2);
	a[0][0] = 1;
	a[0][1] = -2.5;
	a[1][0] = 4;
	a[1][1] = 5.2;

	Matrix exp2(2, 2);
	exp2[0][0] = -9;
	exp2[0][1] = -15.5;
	exp2[1][0] = 24.8;
	exp2[1][1] = 17.04;

	EXPECT_TRUE((a * a).isApproxEqual(exp2));
	EXPECT_TRUE(a.power(2).isApproxEqual(exp2));

	// Rectangular multiplication: (2x3) * (3x2) -> (2x2)
	Matrix m1(2, 3);
	m1[0][0] = 1;
	m1[0][1] = 2;
	m1[0][2] = 3;
	m1[1][0] = 4;
	m1[1][1] = 5;
	m1[1][2] = 6;

	Matrix m2(3, 2);
	m2[0][0] = 7;
	m2[0][1] = 8;
	m2[1][0] = 9;
	m2[1][1] = 10;
	m2[2][0] = 11;
	m2[2][1] = 12;

	Matrix mProd(2, 2);
	mProd[0][0] = 58;
	mProd[0][1] = 64;
	mProd[1][0] = 139;
	mProd[1][1] = 154;

	EXPECT_TRUE((m1 * m2).isApproxEqual(mProd));

	// 2. Complex cases: [i 0; 0 i]^2 = [-1 0; 0 -1] and ^4 = [1 0; 0 1]
	std::complex<double> I(0.0, 1.0);
	Matrix c(2, 2);
	c[0][0] = I;
	c[0][1] = 0;
	c[1][0] = 0;
	c[1][1] = I;

	Matrix c2(2, 2);
	c2[0][0] = -1;
	c2[0][1] = 0;
	c2[1][0] = 0;
	c2[1][1] = -1;

	EXPECT_TRUE(c.power(2).isApproxEqual(c2));
	EXPECT_TRUE(c.power(4).isApproxEqual(Matrix::identity(2)));

	// 3. Edge cases
	Matrix id2 = Matrix::identity(2);
	Matrix id3 = Matrix::identity(3);
	EXPECT_TRUE(id2.isSquare());
	EXPECT_TRUE((a * id2).isApproxEqual(a));
	EXPECT_TRUE(a.power(1).isApproxEqual(a));
	EXPECT_TRUE(id3.power(10).isApproxEqual(id3));

	// 4. Error cases
	Matrix rect(2, 3);
	EXPECT_THROW(rect * a, std::invalid_argument);
	EXPECT_THROW(rect.power(2), std::invalid_argument);
	EXPECT_THROW(a.power(0), std::invalid_argument);
	EXPECT_THROW(a.power(-1), std::invalid_argument);

	// Overflow throws std::runtime_error
	Matrix huge(2, 2);
	huge[0][0] = 1e200;
	huge[1][1] = 1e200;
	EXPECT_THROW(huge * huge, std::runtime_error);
	EXPECT_THROW(huge.power(2), std::runtime_error);

	return testSummary("test_mul_pow");
}