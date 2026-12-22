#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

#include "Matrix.h"

namespace {

std::string readCleanLine() {
	std::string line;
	if (!std::getline(std::cin, line)) {
		throw std::invalid_argument("Unexpected end of input");
	}
	if (!line.empty() && line.back() == '\r') {
		line.pop_back();
	}
	return line;
}

int parsePositiveInt(const std::string& line) {
	if (line.empty()) {
		throw std::invalid_argument("Empty exponent");
	}
	for (unsigned char ch : line) {
		if (ch < '0' || ch > '9') {
			throw std::invalid_argument("Exponent must be a positive integer");
		}
	}
	long long val = 0;
	for (char ch : line) {
		val = val * 10 + (ch - '0');
		if (val > std::numeric_limits<int>::max()) {
			throw std::invalid_argument("Exponent overflow");
		}
	}
	if (val < 1) {
		throw std::invalid_argument("Exponent must be >= 1");
	}
	return static_cast<int>(val);
}

}  // namespace

int main() {
	try {
		std::string firstLine = readCleanLine();
		Matrix A = Matrix::fromString(firstLine);

		std::string opLine = readCleanLine();
		if (opLine.size() != 1) {
			throw std::invalid_argument("Operator must be a single character");
		}
		char op = opLine[0];

		switch (op) {
			case '+': {
				Matrix B = Matrix::fromString(readCleanLine());
				if (!A.sameSize(B)) {
					throw std::invalid_argument("Dimension mismatch for +");
				}
				std::cout << (A + B).toString() << '\n';
				break;
			}
			case '-': {
				Matrix B = Matrix::fromString(readCleanLine());
				if (!A.sameSize(B)) {
					throw std::invalid_argument("Dimension mismatch for -");
				}
				std::cout << (A - B).toString() << '\n';
				break;
			}
			case '*': {
				Matrix B = Matrix::fromString(readCleanLine());
				if (!A.canMultiply(B)) {
					throw std::invalid_argument("Dimension mismatch for *");
				}
				std::cout << (A * B).toString() << '\n';
				break;
			}
			case '^': {
				if (!A.isSquare()) {
					throw std::invalid_argument("Non-square matrix for ^");
				}
				int exp = parsePositiveInt(readCleanLine());
				std::cout << A.power(exp).toString() << '\n';
				break;
			}
			case 'T': {
				std::cout << A.transpose().toString() << '\n';
				break;
			}
			case 'D': {
				if (!A.isSquare()) {
					throw std::invalid_argument("Non-square matrix for D");
				}
				std::cout << formatComplex(A.determinant()) << '\n';
				break;
			}
			case 'I': {
				if (!A.isSquare()) {
					throw std::invalid_argument("Non-square matrix for I");
				}
				std::cout << A.inverse().toString() << '\n';
				break;
			}
			case '/': {
				Matrix B = Matrix::fromString(readCleanLine());
				if (!B.isSquare() || !A.canMultiply(B)) {
					throw std::invalid_argument("Dimension mismatch for /");
				}
				std::cout << (A / B).toString() << '\n';
				break;
			}
			default:
				throw std::invalid_argument("Invalid operator");
		}
	} catch (const std::exception& e) {
		std::cout << "ERROR\n";
#ifdef DEBUG
		std::cerr << "[DEBUG] " << e.what() << '\n';
#endif
	}

	return 0;
}
