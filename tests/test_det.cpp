#include "../src/Matrix.h"
#include "test_utils.h"

#include <cmath>
#include <limits>
#include <stdexcept>

int main() {
	Matrix id = Matrix::identity(3);
	EXPECT_TRUE(id.isSquare());

	// Reference Ex 4: det([1 -2.5; 4 5.2]) = 15.2
	Matrix a(2, 2);
	a[0][0] = 1;
	a[0][1] = -2.5;
	a[1][0] = 4;
	a[1][1] = 5.2;
	EXPECT_TRUE(std::abs(a.determinant() - Complex(15.2, 0.0)) < PIVOT_EPS);

	// Identity determinant = 1
	EXPECT_TRUE(std::abs(id.determinant() - Complex(1.0, 0.0)) < PIVOT_EPS);

	// Complex 2x2: det([i 1; 0 2]) = 2i
	Matrix c(2, 2);
	c[0][0] = Complex(0, 1);
	c[0][1] = 1;
	c[1][0] = 0;
	c[1][1] = 2;
	EXPECT_TRUE(std::abs(c.determinant() - Complex(0.0, 2.0)) < PIVOT_EPS);

	// 1x1 complex determinant
	Matrix oneByOne(1, 1);
	oneByOne[0][0] = Complex(2.0, 3.0);
	EXPECT_TRUE(std::abs(oneByOne.determinant() - Complex(2.0, 3.0)) < PIVOT_EPS);

	// 3x3 complex determinant: det = 3 + 8i
	Matrix complex3(3, 3);
	complex3[0][0] = Complex(0.0, 1.0);
	complex3[0][1] = 1.0;
	complex3[0][2] = 0.0;
	complex3[1][0] = 0.0;
	complex3[1][1] = 2.0;
	complex3[1][2] = 3.0;
	complex3[2][0] = 1.0;
	complex3[2][1] = 0.0;
	complex3[2][2] = 4.0;
	EXPECT_TRUE(std::abs(complex3.determinant() - Complex(3.0, 8.0)) < PIVOT_EPS);

	// Partial pivoting requires a row swap and flips the determinant sign.
	Matrix rowSwap(3, 3);
	rowSwap[0][0] = 1.0;
	rowSwap[0][1] = 2.0;
	rowSwap[0][2] = 3.0;
	rowSwap[1][0] = 0.0;
	rowSwap[1][1] = 1.0;
	rowSwap[1][2] = 4.0;
	rowSwap[2][0] = 5.0;
	rowSwap[2][1] = 6.0;
	rowSwap[2][2] = 0.0;
	EXPECT_TRUE(std::abs(rowSwap.determinant() - Complex(1.0, 0.0)) < PIVOT_EPS);

	// A complex singular matrix has determinant zero.
	Matrix singularComplex(2, 2);
	singularComplex[0][0] = Complex(0.0, 1.0);
	singularComplex[0][1] = 1.0;
	singularComplex[1][0] = Complex(0.0, 2.0);
	singularComplex[1][1] = 2.0;
	EXPECT_TRUE(std::abs(singularComplex.determinant()) < PIVOT_EPS);

	// Small pivots above PIVOT_EPS should not be mistaken for a small product.
	Matrix smallProduct(2, 2);
	smallProduct[0][0] = 1e-5;
	smallProduct[0][1] = 0.0;
	smallProduct[1][0] = 0.0;
	smallProduct[1][1] = 1e-5;
	EXPECT_TRUE(std::abs(smallProduct.determinant() - Complex(1e-10, 0.0)) < PIVOT_EPS);

	// A pivot below PIVOT_EPS is treated as zero.
	Matrix tinyPivot(2, 2);
	tinyPivot[0][0] = 1e-10;
	tinyPivot[0][1] = 0.0;
	tinyPivot[1][0] = 0.0;
	tinyPivot[1][1] = 1.0;
	EXPECT_TRUE(std::abs(tinyPivot.determinant()) < PIVOT_EPS);

	// Non-finite matrix data throws std::runtime_error.
	Matrix nonFinite(2, 2);
	nonFinite[0][0] = std::numeric_limits<double>::infinity();
	EXPECT_THROW(nonFinite.determinant(), std::runtime_error);

	// NaN in a lower row must be caught during pivot search.
	Matrix nanLower(2, 2);
	nanLower[0][0] = 1.0;
	nanLower[1][0] = std::numeric_limits<double>::quiet_NaN();
	nanLower[1][1] = 1.0;
	EXPECT_THROW(nanLower.determinant(), std::runtime_error);

	// Finite entries whose determinant overflows must throw std::runtime_error.
	Matrix overflowDet(2, 2);
	overflowDet[0][0] = 1e200;
	overflowDet[1][1] = 1e200;
	EXPECT_THROW(overflowDet.determinant(), std::runtime_error);

	// Non-square throws
	Matrix rect(2, 3);
	EXPECT_THROW(rect.determinant(), std::invalid_argument);

	return testSummary("test_det");
}
