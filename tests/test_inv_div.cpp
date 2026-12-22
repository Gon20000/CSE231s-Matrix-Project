#include "../src/Matrix.h"
#include "test_utils.h"

#include <stdexcept>

int main() {
	Matrix id = Matrix::identity(2);
	EXPECT_TRUE(id.isSquare());

	// TODO (Inverse/Div Owner): Replace this placeholder with active tests once matrix_inv_div.cpp is done.
	EXPECT_THROW(id.inverse(), std::logic_error);

	/* Uncomment once matrix_inv_div.cpp is implemented:
	// Reference Ex 5: inv([1 -2.5; 4 5.2]) = [0.3421 0.1645; -0.2632 0.0658]
	Matrix a(2, 2);
	a[0][0] = 1; a[0][1] = -2.5;
	a[1][0] = 4; a[1][1] = 5.2;

	Matrix expInv(2, 2);
	expInv[0][0] = 0.3421;  expInv[0][1] = 0.1645;
	expInv[1][0] = -0.2632; expInv[1][1] = 0.0658;
	EXPECT_TRUE(a.inverse().isApproxEqual(expInv, 1e-4));

	// A / A = I (once operator* is also implemented)
	EXPECT_TRUE((a / a).isApproxEqual(Matrix::identity(2)));

	// Singular matrix throws
	Matrix sing(2, 2);
	sing[0][0] = 1; sing[0][1] = 2;
	sing[1][0] = 2; sing[1][1] = 4;
	EXPECT_THROW(sing.inverse(), std::runtime_error);
	EXPECT_THROW(a / sing, std::runtime_error);
	*/

	return testSummary("test_inv_div");
}
