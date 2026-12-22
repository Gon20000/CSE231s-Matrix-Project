#include "../src/Matrix.h"
#include "test_utils.h"

#include <stdexcept>

int main() {
	Matrix a(2, 3);
	EXPECT_EQ(a.getRows(), 2);
	EXPECT_EQ(a.getCols(), 3);

	// TODO (Transpose Owner): Replace this placeholder with active tests once matrix_transpose.cpp is done.
	EXPECT_THROW(a.transpose(), std::logic_error);

	/* Uncomment once matrix_transpose.cpp is implemented:
	// Real rectangular transpose
	Matrix m(2, 3);
	m[0][0] = 1; m[0][1] = -2.5; m[0][2] = 3;
	m[1][0] = 4; m[1][1] = 5.2;  m[1][2] = Complex(0, 2); // NOT conjugated!

	Matrix t = m.transpose();
	EXPECT_EQ(t.getRows(), 3);
	EXPECT_EQ(t.getCols(), 2);
	EXPECT_EQ(t[0][0], Complex(1, 0));
	EXPECT_EQ(t[1][0], Complex(-2.5, 0));
	EXPECT_EQ(t[2][1], Complex(0, 2)); // Verify standard transpose, not conjugate transpose

	EXPECT_TRUE(t.transpose().isApproxEqual(m));
	*/

	return testSummary("test_transpose");
}
