#include "../src/Matrix.h"
#include "test_utils.h"

#include <limits>
#include <stdexcept>

int main() {
	Matrix id = Matrix::identity(2);
	EXPECT_TRUE(id.isSquare());
	EXPECT_TRUE(id.inverse().isApproxEqual(id));

	// Reference Ex 5: inv([1 -2.5; 4 5.2]) = [0.3421 0.1645; -0.2632 0.0658]
	Matrix a(2, 2);
	a[0][0] = 1;
	a[0][1] = -2.5;
	a[1][0] = 4;
	a[1][1] = 5.2;

	Matrix expInv(2, 2);
	expInv[0][0] = 0.3421;
	expInv[0][1] = 0.1645;
	expInv[1][0] = -0.2632;
	expInv[1][1] = 0.0658;
	EXPECT_TRUE(a.inverse().isApproxEqual(expInv, 1e-4));

	// A / A = I
	EXPECT_TRUE((a / a).isApproxEqual(Matrix::identity(2)));

	// Pivoting moves a usable pivot into the current row.
	Matrix needsSwap(2, 2);
	needsSwap[0][1] = 1;
	needsSwap[1][0] = 1;
	EXPECT_TRUE(needsSwap.inverse().isApproxEqual(needsSwap));

	// Complex diagonal and scalar inverses.
	const Complex i(0.0, 1.0);
	Matrix complexDiagonal(2, 2);
	complexDiagonal[0][0] = i;
	complexDiagonal[1][1] = 2.0;

	Matrix expectedComplexInverse(2, 2);
	expectedComplexInverse[0][0] = -i;
	expectedComplexInverse[1][1] = 0.5;
	EXPECT_TRUE(complexDiagonal.inverse().isApproxEqual(expectedComplexInverse));
	EXPECT_TRUE((complexDiagonal * complexDiagonal.inverse())
	                .isApproxEqual(Matrix::identity(2)));
	EXPECT_TRUE((complexDiagonal / complexDiagonal).isApproxEqual(Matrix::identity(2)));

	Matrix complexScalar(1, 1);
	complexScalar[0][0] = Complex(2.0, 3.0);
	Matrix expectedComplexScalarInverse(1, 1);
	expectedComplexScalarInverse[0][0] = Complex(2.0 / 13.0, -3.0 / 13.0);
	EXPECT_TRUE(complexScalar.inverse().isApproxEqual(expectedComplexScalarInverse));

	// Non-diagonal complex 2x2 inverse check.
	Matrix complexFull(2, 2);
	complexFull[0][0] = Complex(1.0, 1.0);
	complexFull[0][1] = Complex(2.0, -1.0);
	complexFull[1][0] = Complex(0.0, 3.0);
	complexFull[1][1] = Complex(1.0, -2.0);
	EXPECT_TRUE((complexFull * complexFull.inverse()).isApproxEqual(Matrix::identity(2)));

	// Rectangular left-hand matrices can be divided by a compatible square matrix.
	Matrix rectangular(2, 3);
	rectangular[0][0] = 1;
	rectangular[0][1] = 2;
	rectangular[0][2] = 3;
	rectangular[1][0] = 4;
	rectangular[1][1] = 5;
	rectangular[1][2] = 6;
	const Matrix identity3 = Matrix::identity(3);
	EXPECT_TRUE((rectangular / identity3).isApproxEqual(rectangular));

	// Non-identity rectangular division verifies rhs is inverted.
	Matrix divisor3(3, 3);
	divisor3[0][0] = 2;
	divisor3[0][1] = 1;
	divisor3[1][1] = 3;
	divisor3[1][2] = 1;
	divisor3[2][0] = 1;
	divisor3[2][2] = 4;
	EXPECT_TRUE(((rectangular / divisor3) * divisor3).isApproxEqual(rectangular));

	// Invalid shapes and singular matrices throw.
	Matrix nonsquare(2, 3);
	EXPECT_THROW(nonsquare.inverse(), std::invalid_argument);

	Matrix sing(2, 2);
	sing[0][0] = 1;
	sing[0][1] = 2;
	sing[1][0] = 2;
	sing[1][1] = 4;
	EXPECT_THROW(sing.inverse(), std::runtime_error);
	EXPECT_THROW(a / sing, std::runtime_error);

	Matrix nonsquareDivisor(2, 3);
	EXPECT_THROW(a / nonsquareDivisor, std::invalid_argument);
	EXPECT_THROW(a / identity3, std::invalid_argument);

	Matrix nonFinitePivot(1, 1);
	nonFinitePivot[0][0] = Complex(std::numeric_limits<double>::infinity(), 0.0);
	EXPECT_THROW(nonFinitePivot.inverse(), std::runtime_error);

	return testSummary("test_inv_div");
}
