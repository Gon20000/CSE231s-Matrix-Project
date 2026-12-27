#include "../src/Matrix.h"
#include "test_utils.h"

#include <cmath>
#include <limits>
#include <stdexcept>

int main() {
	Matrix a(2, 2, Complex(1.0, 0.0));
	Matrix b(2, 2, Complex(2.0, 0.0));
	EXPECT_TRUE(a.sameSize(b));

	Matrix m1(2, 2);
	m1[0][0] = Complex(1, 2);
	m1[0][1] = Complex(-2.5, 0);
	m1[1][0] = Complex(4, -1);
	m1[1][1] = Complex(5.25, 3);

	Matrix m2(2, 2);
	m2[0][0] = Complex(3, -2);
	m2[0][1] = Complex(4.2, 0);
	m2[1][0] = Complex(-1, 1);
	m2[1][1] = Complex(0, -3);

	Matrix sum = m1 + m2;
	Matrix expSum(2, 2);
	expSum[0][0] = Complex(4, 0);
	expSum[0][1] = Complex(1.7, 0);
	expSum[1][0] = Complex(3, 0);
	expSum[1][1] = Complex(5.25, 0);
	EXPECT_TRUE(sum.isApproxEqual(expSum));

	Matrix diff = m1 - m2;
	EXPECT_TRUE(diff.isApproxEqual(m1 + (Matrix(2, 2) - m2)));

	Matrix bad(1, 2);
	EXPECT_THROW(m1 + bad, std::invalid_argument);
	EXPECT_THROW(m1 - bad, std::invalid_argument);
	EXPECT_THROW(m1 += bad, std::invalid_argument);
	EXPECT_THROW(m1 -= bad, std::invalid_argument);

	// In-place operators return the original matrix and operate on complex values.
	Matrix inPlaceSum(2, 2);
	inPlaceSum[0][0] = Complex(2, 3);
	inPlaceSum[0][1] = Complex(-1, 4);
	inPlaceSum[1][0] = Complex(0, -2);
	inPlaceSum[1][1] = Complex(5, 1);
	Matrix inPlaceAddend(2, 2);
	inPlaceAddend[0][0] = Complex(-2, 1);
	inPlaceAddend[0][1] = Complex(3, -4);
	inPlaceAddend[1][0] = Complex(4, 2);
	inPlaceAddend[1][1] = Complex(-5, -1);

	Matrix& sumReference = inPlaceSum += inPlaceAddend;
	EXPECT_TRUE(&sumReference == &inPlaceSum);
	Matrix expSumInPlace(2, 2);
	expSumInPlace[0][0] = Complex(0, 4);
	expSumInPlace[0][1] = Complex(2, 0);
	expSumInPlace[1][0] = Complex(4, 0);
	expSumInPlace[1][1] = Complex(0, 0);
	EXPECT_TRUE(inPlaceSum.isApproxEqual(expSumInPlace));

	inPlaceSum[0][0] = Complex(2, 3);
	inPlaceSum[0][1] = Complex(-1, 4);
	inPlaceSum[1][0] = Complex(0, -2);
	inPlaceSum[1][1] = Complex(5, 1);
	Matrix& diffReference = inPlaceSum -= inPlaceAddend;
	EXPECT_TRUE(&diffReference == &inPlaceSum);
	Matrix expDiff(2, 2);
	expDiff[0][0] = Complex(4, 2);
	expDiff[0][1] = Complex(-4, 8);
	expDiff[1][0] = Complex(-4, -4);
	expDiff[1][1] = Complex(10, 2);
	EXPECT_TRUE(inPlaceSum.isApproxEqual(expDiff));

	// Non-mutating operators leave both operands unchanged.
	Matrix originalLhs = m1;
	Matrix originalRhs = m2;
	Matrix viaOperator = m1 + m2;
	Matrix viaOperatorDiff = m1 - m2;
	Matrix expOperatorDiff(2, 2);
	expOperatorDiff[0][0] = Complex(-2, 4);
	expOperatorDiff[0][1] = Complex(-6.7, 0);
	expOperatorDiff[1][0] = Complex(5, -2);
	expOperatorDiff[1][1] = Complex(5.25, 6);
	EXPECT_TRUE(m1.isApproxEqual(originalLhs));
	EXPECT_TRUE(m2.isApproxEqual(originalRhs));
	EXPECT_TRUE(viaOperator.isApproxEqual(expSum));
	EXPECT_TRUE(viaOperatorDiff.isApproxEqual(expOperatorDiff));

	// An infinity or NaN in the result must be rejected for both operators.
	Matrix finite(1, 1);
	finite[0][0] = Complex(std::numeric_limits<double>::max(), 0);
	Matrix finiteOverflow(1, 1);
	finiteOverflow[0][0] = Complex(std::numeric_limits<double>::max(), 0);
	EXPECT_THROW(finite += finiteOverflow, std::runtime_error);
	EXPECT_THROW(finite + finiteOverflow, std::runtime_error);

	Matrix finiteImaginary(1, 1, Complex(1, 0));
	Matrix infinityReal(1, 1);
	infinityReal[0][0] = Complex(std::numeric_limits<double>::infinity(), 0);
	EXPECT_THROW(finiteImaginary -= infinityReal, std::runtime_error);
	EXPECT_THROW(finiteImaginary - infinityReal, std::runtime_error);

	Matrix nanImaginary(1, 1);
	nanImaginary[0][0] = Complex(0, std::numeric_limits<double>::quiet_NaN());
	EXPECT_THROW(finite + nanImaginary, std::runtime_error);
	EXPECT_THROW(finite -= nanImaginary, std::runtime_error);

	return testSummary("test_basic");
}
