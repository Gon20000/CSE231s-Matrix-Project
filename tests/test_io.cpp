#include "../src/Matrix.h"
#include "test_utils.h"

#include <cmath>
#include <stdexcept>

int main() {
	// Core sanity check so this starter test compiles and passes before implementation.
	Matrix m(1, 1, Complex(3.0, -4.0));
	EXPECT_EQ(m.getRows(), 1);
	EXPECT_EQ(m.getCols(), 1);

	// TODO (IO Owner): Replace this placeholder with active tests once matrix_io.cpp is done.
	EXPECT_THROW(parseComplex("3"), std::logic_error);

	/* Uncomment once matrix_io.cpp is implemented:
	// Complex parsing
	EXPECT_TRUE(std::abs(parseComplex("3") - Complex(3.0, 0.0)) < PIVOT_EPS);
	EXPECT_TRUE(std::abs(parseComplex("-2.5") - Complex(-2.5, 0.0)) < PIVOT_EPS);
	EXPECT_TRUE(std::abs(parseComplex("i") - Complex(0.0, 1.0)) < PIVOT_EPS);
	EXPECT_TRUE(std::abs(parseComplex("-i") - Complex(0.0, -1.0)) < PIVOT_EPS);
	EXPECT_TRUE(std::abs(parseComplex("2-3i") - Complex(2.0, -3.0)) < PIVOT_EPS);
	EXPECT_THROW(parseComplex("3++4i"), std::invalid_argument);
	EXPECT_THROW(parseComplex("inf"), std::invalid_argument);
	EXPECT_THROW(parseComplex("0x10"), std::invalid_argument);

	// Formatting
	EXPECT_EQ(formatDouble(-0.0), std::string("0"));
	EXPECT_EQ(formatDouble(3.5000), std::string("3.5"));
	EXPECT_EQ(formatComplex(Complex(0.0, -1.0)), std::string("-i"));
	EXPECT_EQ(formatComplex(Complex(2.0, 1.0)), std::string("2+i"));
	EXPECT_EQ(formatComplex(Complex(2.0, -3.0)), std::string("2-3i"));

	// Matrix::fromString & toString
	Matrix a = Matrix::fromString("[1 -2.5;4 5.2]");
	EXPECT_EQ(a.toString(), std::string("[1 -2.5;4 5.2]"));
	EXPECT_THROW(Matrix::fromString("[1 -2.5 10;4 5.2]"), std::invalid_argument);
	EXPECT_THROW(Matrix::fromString("[]"), std::invalid_argument);
	EXPECT_THROW(Matrix::fromString("[1 2] extra"), std::invalid_argument);
	*/

	return testSummary("test_io");
}
