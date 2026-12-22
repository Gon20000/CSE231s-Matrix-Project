#include "../src/Matrix.h"
#include "test_utils.h"

#include <cmath>
#include <stdexcept>

int main() {
	Matrix id = Matrix::identity(3);
	EXPECT_TRUE(id.isSquare());

	// TODO (Determinant Owner): Replace this placeholder with active tests once matrix_det.cpp is done.
	EXPECT_THROW(id.determinant(), std::logic_error);

	/* Uncomment once matrix_det.cpp is implemented:
	// Reference Ex 4: det([1 -2.5; 4 5.2]) = 15.2
	Matrix a(2, 2);
	a[0][0] = 1; a[0][1] = -2.5;
	a[1][0] = 4; a[1][1] = 5.2;
	EXPECT_TRUE(std::abs(a.determinant() - Complex(15.2, 0.0)) < PIVOT_EPS);

	// Identity determinant = 1
	EXPECT_TRUE(std::abs(id.determinant() - Complex(1.0, 0.0)) < PIVOT_EPS);

	// Complex 2x2: det([i 1; 0 2]) = 2i
	Matrix c(2, 2);
	c[0][0] = Complex(0, 1); c[0][1] = 1;
	c[1][0] = 0;             c[1][1] = 2;
	EXPECT_TRUE(std::abs(c.determinant() - Complex(0.0, 2.0)) < PIVOT_EPS);

	// Non-square throws
	Matrix rect(2, 3);
	EXPECT_THROW(rect.determinant(), std::invalid_argument);
	*/

	return testSummary("test_det");
}
