#include "../src/Matrix.h"
#include "test_utils.h"

#include <stdexcept>

int main() {
	Matrix a(2, 2, Complex(1.0, 0.0));
	Matrix b(2, 2, Complex(2.0, 0.0));
	EXPECT_TRUE(a.sameSize(b));

	// TODO (Basic Ops Owner): Replace this placeholder with active tests once matrix_basic.cpp is done.
	EXPECT_THROW(a + b, std::logic_error);

	/* Uncomment once matrix_basic.cpp is implemented:
	Matrix m1(2, 2);
	m1[0][0] = Complex(1, 2);   m1[0][1] = Complex(-2.5, 0);
	m1[1][0] = Complex(4, -1);  m1[1][1] = Complex(5.25, 3);

	Matrix m2(2, 2);
	m2[0][0] = Complex(3, -2);  m2[0][1] = Complex(4.2, 0);
	m2[1][0] = Complex(-1, 1);  m2[1][1] = Complex(0, -3);

	Matrix sum = m1 + m2;
	Matrix expSum(2, 2);
	expSum[0][0] = Complex(4, 0);    expSum[0][1] = Complex(1.7, 0);
	expSum[1][0] = Complex(3, 0);    expSum[1][1] = Complex(5.25, 0);
	EXPECT_TRUE(sum.isApproxEqual(expSum));

	Matrix diff = m1 - m2;
	EXPECT_TRUE(diff.isApproxEqual(m1 + (Matrix(2, 2) - m2)));

	Matrix bad(1, 2);
	EXPECT_THROW(m1 + bad, std::invalid_argument);
	EXPECT_THROW(m1 - bad, std::invalid_argument);
	*/

	return testSummary("test_basic");
}
