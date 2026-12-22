#include "../src/Matrix.h"
#include "test_utils.h"

#include <stdexcept>

int main() {
    Matrix id = Matrix::identity(2);
    EXPECT_TRUE(id.isSquare());

    // Reference Ex 2: [1 -2.5; 4 5.2] ^ 2 = [-9 -15.5; 24.8 17.04]
    Matrix a(2, 2);
    a[0][0] = 1; a[0][1] = -2.5;
    a[1][0] = 4; a[1][1] = 5.2;

    Matrix exp2(2, 2);
    exp2[0][0] = -9;   exp2[0][1] = -15.5;
    exp2[1][0] = 24.8; exp2[1][1] = 17.04;

    EXPECT_TRUE((id * id).isApproxEqual(id));
    EXPECT_TRUE((a * a).isApproxEqual(exp2));

    Matrix incompatible(3, 2);
    EXPECT_THROW(a * incompatible, std::invalid_argument);

    return testSummary("test_mul_pow");
}
