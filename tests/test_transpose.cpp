#include "../src/Matrix.h"
#include "test_utils.h"

void testRectangularMatrix() {
	Matrix original(2, 3);
	original[0][0] = Complex(1.0, 2.0);
	original[0][1] = Complex(2.0, -3.0);
	original[0][2] = Complex(3.0, 4.0);
	original[1][0] = Complex(4.0, 5.0);
	original[1][1] = Complex(5.0, -6.0);
	original[1][2] = Complex(6.0, 7.0);

	const Matrix transposed = original.transpose();

	EXPECT_EQ(transposed.getRows(), 3);
	EXPECT_EQ(transposed.getCols(), 2);
	EXPECT_EQ(transposed[0][0], Complex(1.0, 2.0));
	EXPECT_EQ(transposed[0][1], Complex(4.0, 5.0));
	EXPECT_EQ(transposed[1][0], Complex(2.0, -3.0));
	EXPECT_EQ(transposed[1][1], Complex(5.0, -6.0));
	EXPECT_EQ(transposed[2][0], Complex(3.0, 4.0));
	EXPECT_EQ(transposed[2][1], Complex(6.0, 7.0));
}

void testSquareMatrix() {
	Matrix original(3, 3);
	for (int row = 0; row < 3; ++row) {
		for (int col = 0; col < 3; ++col) {
			original[row][col] = Complex(row * 3 + col + 1, 0.0);
		}
	}

	const Matrix transposed = original.transpose();

	EXPECT_EQ(transposed.getRows(), 3);
	EXPECT_EQ(transposed.getCols(), 3);
	for (int row = 0; row < 3; ++row) {
		for (int col = 0; col < 3; ++col) {
			EXPECT_EQ(transposed[row][col], original[col][row]);
		}
	}
}

void testSingleRowAndColumn() {
	Matrix row(1, 4);
	row[0][0] = Complex(10.0, 1.0);
	row[0][1] = Complex(20.0, 2.0);
	row[0][2] = Complex(30.0, 3.0);
	row[0][3] = Complex(40.0, 4.0);

	const Matrix column = row.transpose();
	EXPECT_EQ(column.getRows(), 4);
	EXPECT_EQ(column.getCols(), 1);
	for (int i = 0; i < 4; ++i) {
		EXPECT_EQ(column[i][0], row[0][i]);
	}

	const Matrix rowAgain = column.transpose();
	EXPECT_EQ(rowAgain.getRows(), 1);
	EXPECT_EQ(rowAgain.getCols(), 4);
	EXPECT_TRUE(rowAgain.isApproxEqual(row));
}

void testSingleElement() {
	Matrix original(1, 1);
	original[0][0] = Complex(-8.5, 3.25);

	const Matrix transposed = original.transpose();
	EXPECT_EQ(transposed.getRows(), 1);
	EXPECT_EQ(transposed.getCols(), 1);
	EXPECT_EQ(transposed[0][0], Complex(-8.5, 3.25));
}

void testTransposeTwiceAndInputUnchanged() {
	Matrix original(2, 3);
	original[0][0] = Complex(1.5, 2.5);
	original[0][1] = Complex(-2.0, 0.5);
	original[0][2] = Complex(3.25, -4.0);
	original[1][0] = Complex(5.0, 6.0);
	original[1][1] = Complex(-7.5, 8.0);
	original[1][2] = Complex(9.0, -10.0);
	const Matrix originalCopy = original;

	const Matrix roundTrip = original.transpose().transpose();
	EXPECT_TRUE(roundTrip.isApproxEqual(original));
	EXPECT_TRUE(original.isApproxEqual(originalCopy));
}

void testMaximumDimension() {
	Matrix original(1, MAX_DIM);
	for (int col = 0; col < MAX_DIM; ++col) {
		original[0][col] = Complex(col + 1.0, -col - 0.5);
	}

	const Matrix transposed = original.transpose();
	EXPECT_EQ(transposed.getRows(), MAX_DIM);
	EXPECT_EQ(transposed.getCols(), 1);
	EXPECT_EQ(transposed[0][0], original[0][0]);
	EXPECT_EQ(transposed[MAX_DIM - 1][0], original[0][MAX_DIM - 1]);
	EXPECT_TRUE(transposed.transpose().isApproxEqual(original));
}

int main() {
	testRectangularMatrix();
	testSquareMatrix();
	testSingleRowAndColumn();
	testSingleElement();
	testTransposeTwiceAndInputUnchanged();
	testMaximumDimension();

	return testSummary("test_transpose");
}
