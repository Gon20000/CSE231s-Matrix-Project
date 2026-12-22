#include "../src/Matrix.h"
#include "test_utils.h"

#include <complex>
#include <stdexcept>

int main() {
	// Reference real-valued inverse.
	Matrix a(2, 2);
	a[0][0] = 1; a[0][1] = -2.5;
	a[1][0] = 4; a[1][1] = 5.2;

	Matrix expectedInverse(2, 2);
	expectedInverse[0][0] = 0.3421;  expectedInverse[0][1] = 0.1645;
	expectedInverse[1][0] = -0.2632; expectedInverse[1][1] = 0.0658;
	EXPECT_TRUE(a.inverse().isApproxEqual(expectedInverse, 1e-4));

	// Complex inverse and product check.
	Matrix complexMatrix(2, 2);
	complexMatrix[0][0] = Complex(0.0, 1.0);
	complexMatrix[1][1] = Complex(2.0, 0.0);
	Matrix expectedComplexInverse(2, 2);
	expectedComplexInverse[0][0] = Complex(0.0, -1.0);
	expectedComplexInverse[1][1] = Complex(0.5, 0.0);
	EXPECT_TRUE(complexMatrix.inverse().isApproxEqual(expectedComplexInverse));
	EXPECT_TRUE((complexMatrix * complexMatrix.inverse()).isApproxEqual(Matrix::identity(2)));

	Matrix id = Matrix::identity(3);
	EXPECT_TRUE(id.inverse().isApproxEqual(id));
	EXPECT_TRUE((a / a).isApproxEqual(Matrix::identity(2)));

	// Right division by a square matrix supports a rectangular left operand.
	Matrix rectangular(2, 3);
	rectangular[0][0] = 1; rectangular[0][1] = 2; rectangular[0][2] = 3;
	rectangular[1][0] = 4; rectangular[1][1] = 5; rectangular[1][2] = 6;
	Matrix rectangularResult = rectangular / Matrix::identity(3);
	EXPECT_EQ(rectangularResult.getRows(), 2);
	EXPECT_EQ(rectangularResult.getCols(), 3);
	EXPECT_TRUE(rectangularResult.isApproxEqual(rectangular));

	Matrix nonsquare(2, 3);
	EXPECT_THROW(nonsquare.inverse(), std::invalid_argument);

	// Singular matrix throws
	Matrix sing(2, 2);
	sing[0][0] = 1; sing[0][1] = 2;
	sing[1][0] = 2; sing[1][1] = 4;
	EXPECT_THROW(sing.inverse(), std::runtime_error);
	EXPECT_THROW(a / sing, std::runtime_error);

	EXPECT_THROW(a / nonsquare, std::invalid_argument);
	Matrix dimensionMismatch(2, 2);
	EXPECT_THROW(rectangular / dimensionMismatch, std::invalid_argument);

	Matrix overflowing(2, 2);
	overflowing[0][0] = 1e-8; overflowing[0][1] = 1e308;
	overflowing[1][0] = 1e-8; overflowing[1][1] = -1e308;
	EXPECT_THROW(overflowing.inverse(), std::runtime_error);

	return testSummary("test_inv_div");
}
