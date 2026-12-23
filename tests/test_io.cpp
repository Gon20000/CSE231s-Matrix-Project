#include "../src/Matrix.h"
#include "test_utils.h"

#include <cmath>
#include <sstream>
#include <stdexcept>

int main() {
	// Core sanity check
	Matrix m(1, 1, Complex(3.0, -4.0));
	EXPECT_EQ(m.getRows(), 1);
	EXPECT_EQ(m.getCols(), 1);

	// Complex parsing
	EXPECT_TRUE(std::abs(parseComplex("3") - Complex(3.0, 0.0)) < PIVOT_EPS);
	EXPECT_TRUE(std::abs(parseComplex("-2.5") - Complex(-2.5, 0.0)) < PIVOT_EPS);
	EXPECT_TRUE(std::abs(parseComplex("i") - Complex(0.0, 1.0)) < PIVOT_EPS);
	EXPECT_TRUE(std::abs(parseComplex("+i") - Complex(0.0, 1.0)) < PIVOT_EPS);
	EXPECT_TRUE(std::abs(parseComplex("-i") - Complex(0.0, -1.0)) < PIVOT_EPS);
	EXPECT_TRUE(std::abs(parseComplex("2-3i") - Complex(2.0, -3.0)) < PIVOT_EPS);
	EXPECT_THROW(parseComplex(".5"), std::invalid_argument);
	EXPECT_THROW(parseComplex("5."), std::invalid_argument);
	EXPECT_THROW(parseComplex("1e-3"), std::invalid_argument);
	EXPECT_THROW(parseComplex("3++4i"), std::invalid_argument);
	EXPECT_THROW(parseComplex("+-i"), std::invalid_argument);
	EXPECT_THROW(parseComplex("inf"), std::invalid_argument);
	EXPECT_THROW(parseComplex("0x10"), std::invalid_argument);
	EXPECT_THROW(parseComplex(std::string(400, '9')), std::invalid_argument);

	// Formatting
	EXPECT_EQ(formatDouble(-0.0), std::string("0"));
	EXPECT_EQ(formatDouble(0.0), std::string("0"));
	EXPECT_EQ(formatDouble(-0.00004), std::string("0"));
	EXPECT_EQ(formatDouble(3.5000), std::string("3.5"));
	EXPECT_EQ(formatDouble(5.2 / 15.2), std::string("0.3421"));
	EXPECT_EQ(formatComplex(Complex(0.0, -1.0)), std::string("-i"));
	EXPECT_EQ(formatComplex(Complex(1e-12, 2.0)), std::string("2i"));
	EXPECT_EQ(formatComplex(Complex(2.0, -1e-12)), std::string("2"));
	EXPECT_EQ(formatComplex(Complex(2.0, 1.0)), std::string("2+i"));
	EXPECT_EQ(formatComplex(Complex(2.0, 1.00001)), std::string("2+i"));
	EXPECT_EQ(formatComplex(Complex(2.0, -3.0)), std::string("2-3i"));

	// Matrix::fromString & toString
	Matrix a = Matrix::fromString("[1 -2.5;4 5.2]");
	EXPECT_EQ(a.toString(), std::string("[1 -2.5;4 5.2]"));

	Matrix b = Matrix::fromString("[1 -2.5 3;4 5.25 6;7 8 9.12]");
	EXPECT_EQ(b.getRows(), 3);
	EXPECT_EQ(b.getCols(), 3);
	EXPECT_EQ(b.toString(), std::string("[1 -2.5 3;4 5.25 6;7 8 9.12]"));

	Matrix c = Matrix::fromString("[i 2-3i;0.01 -1.5i]");
	EXPECT_EQ(c.toString(), std::string("[i 2-3i;0.01 -1.5i]"));

	std::ostringstream oss{};
	c.beautyPrint(oss);
	EXPECT_EQ(oss.str(), std::string("[    i   2-3i ]\n[ 0.01  -1.5i ]\n"));

	EXPECT_THROW(Matrix::fromString("[1 -2.5 10;4 5.2]"), std::invalid_argument);
	EXPECT_THROW(Matrix::fromString("[]"), std::invalid_argument);
	EXPECT_THROW(Matrix::fromString("[1 2] extra"), std::invalid_argument);
	EXPECT_THROW(Matrix::fromString("[1 2][3 4]"), std::invalid_argument);
	EXPECT_THROW(Matrix::fromString("[1 2;]"), std::invalid_argument);
	EXPECT_THROW(Matrix::fromString("[;1 2]"), std::invalid_argument);

	return testSummary("test_io");
}
