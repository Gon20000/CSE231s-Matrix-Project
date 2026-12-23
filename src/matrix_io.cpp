#include "Matrix.h"

#include <cmath>
#include <iomanip>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

std::string fixImag(const std::string& imagPart) {
	if (imagPart.empty() || imagPart == "+") {
		return "+1";
	}
	if (imagPart == "-") {
		return "-1";
	}
	return imagPart;
}

double parseFiniteDouble(const std::string& s, const char* label) {
	double value{0.0};
	try {
		value = std::stod(s);
	} catch (const std::out_of_range&) {
		throw std::invalid_argument(std::string(label) + " out of range");
	}
	if (!std::isfinite(value)) {
		throw std::invalid_argument(std::string(label) + " is not finite");
	}
	return value;
}

}  // namespace

Complex parseComplex(const std::string& token) {
	static const std::string NUM{R"((?:\d+(?:\.\d+)?))"};
	static const std::regex realRegex{R"(([+-]?)" + NUM + R"())"};
	static const std::regex imagRegex{R"(([+-]?(?:)" + NUM + R"()?)i)"};
	static const std::regex complexRegex{R"(([+-]?)" + NUM + R"()([+-](?:)" + NUM + R"()?)i)"};

	if (token.empty()) {
		throw std::invalid_argument("Empty complex number token");
	}

	std::smatch match{};

	if (token.back() != 'i') {
		if (!std::regex_match(token, match, realRegex)) {
			throw std::invalid_argument("Invalid real number format");
		}
		return Complex(parseFiniteDouble(match.str(), "Real part"), 0.0);
	}

	if (std::regex_match(token, match, imagRegex)) {
		const std::string matched{fixImag(match[1].str())};
		return Complex(0.0, parseFiniteDouble(matched, "Imaginary part"));
	}

	if (std::regex_match(token, match, complexRegex)) {
		double realPart{parseFiniteDouble(match[1].str(), "Real part")};
		double imagPart{parseFiniteDouble(fixImag(match[2].str()), "Imaginary part")};
		return Complex(realPart, imagPart);
	}

	throw std::invalid_argument("Invalid complex number format");
}

Matrix Matrix::fromString(const std::string& str) {
	if (str.size() < 3 || str.front() != '[' || str.back() != ']') {
		throw std::invalid_argument("Matrix string must start with '[' and end with ']'");
	}

	std::size_t i{1};
	int prevRowSize{-1};
	int currRowSize{0};
	int rows{0};
	std::string curr{};
	std::vector<Complex> flatData{};

	auto finishRow = [&]() -> void {
		if (prevRowSize == -1) {
			prevRowSize = currRowSize;
			if (prevRowSize < 1 || prevRowSize > MAX_DIM) {
				throw std::invalid_argument("Matrix column count must be between 1 and " + std::to_string(MAX_DIM));
			}
		} else if (currRowSize != prevRowSize) {
			throw std::invalid_argument("Inconsistent row sizes in matrix string");
		}
		currRowSize = 0;
		++rows;
	};

	auto flush = [&]() -> void {
		if (!curr.empty()) {
			flatData.push_back(parseComplex(curr));
			curr.clear();
			++currRowSize;
		}
	};

	while (i < str.size()) {
		switch (str[i]) {
			case ' ':
				flush();
				break;
			case ';':
				flush();
				finishRow();
				break;
			case ']':
				if (i != str.size() - 1) {
					throw std::invalid_argument("Unexpected characters after closing bracket");
				}
				flush();
				finishRow();
				break;
			case '+':
			case '-':
			case '.':
			case 'i':
				curr += str[i];
				break;
			default:
				if (str[i] >= '0' && str[i] <= '9') {
					curr += str[i];
				} else {
					throw std::invalid_argument("Invalid character in matrix string");
				}
				break;
		}

		if (rows > MAX_DIM || currRowSize > MAX_DIM) {
			throw std::invalid_argument("Matrix dimensions exceed maximum allowed size of " + std::to_string(MAX_DIM));
		}

		++i;
	}

	Matrix res{rows, prevRowSize};
	res.data_ = std::move(flatData);
	return res;
}

std::string formatDouble(double val) {
	if (!std::isfinite(val)) {
		throw std::runtime_error("Non-finite value in formatDouble");
	}
	if (std::abs(val) < PRINT_EPS) {
		return "0";
	}

	std::ostringstream oss{};
	oss << std::fixed << std::setprecision(PRINT_PRECISION) << val;
	std::string res{oss.str()};
	while (res.back() == '0') {
		res.pop_back();
	}
	if (res.back() == '.') {
		res.pop_back();
	}
	if (res == "-0") {
		return "0";
	}
	return res;
}

std::string formatComplex(Complex val) {
	if (!std::isfinite(val.real()) || !std::isfinite(val.imag())) {
		throw std::runtime_error("Non-finite value in formatComplex");
	}

	std::string realStr{formatDouble(val.real())};
	std::string imagMag{formatDouble(std::abs(val.imag()))};

	if (imagMag == "0") {
		return realStr;
	}

	bool negImag{val.imag() < 0.0};
	std::string imagBody{(imagMag == "1") ? "i" : (imagMag + "i")};

	if (realStr == "0") {
		return negImag ? ("-" + imagBody) : imagBody;
	}
	return realStr + (negImag ? "-" : "+") + imagBody;
}

std::string Matrix::toString() const {
	std::string res{"["};
	for (int i{0}; i < rows_; ++i) {
		for (int j{0}; j < cols_ - 1; ++j) {
			res += formatComplex((*this)[i][j]) + " ";
		}
		res += formatComplex((*this)[i][cols_ - 1]);
		if (i != rows_ - 1) {
			res += ';';
		}
	}
	return res + ']';
}

void Matrix::beautyPrint(std::ostream& out) const {
	std::vector<std::string> cells{};
	cells.reserve(static_cast<std::size_t>(rows_) * static_cast<std::size_t>(cols_));
	std::vector<std::size_t> colWidths(static_cast<std::size_t>(cols_), 0);

	for (int r{0}; r < rows_; ++r) {
		for (int c{0}; c < cols_; ++c) {
			std::string s{formatComplex((*this)[r][c])};
			std::size_t colIdx{static_cast<std::size_t>(c)};
			if (s.size() > colWidths[colIdx]) {
				colWidths[colIdx] = s.size();
			}
			cells.push_back(std::move(s));
		}
	}

	for (int r{0}; r < rows_; ++r) {
		out << "[ ";
		for (int c{0}; c < cols_; ++c) {
			std::size_t idx{static_cast<std::size_t>(r) * static_cast<std::size_t>(cols_) +
			                static_cast<std::size_t>(c)};
			out << std::setw(static_cast<int>(colWidths[static_cast<std::size_t>(c)])) << cells[idx];
			if (c != cols_ - 1) {
				out << "  ";
			}
		}
		out << " ]\n";
	}
}
