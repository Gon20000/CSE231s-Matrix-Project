#pragma once

#include <iostream>
#include <stdexcept>
#include <string>

inline int& testFailures() {
    static int failures = 0;
    return failures;
}

inline int& testChecks() {
    static int checks = 0;
    return checks;
}

#define EXPECT_TRUE(cond)                                                              \
    do {                                                                               \
        ++testChecks();                                                                \
        if (!(cond)) {                                                                 \
            ++testFailures();                                                          \
            std::cerr << "[FAIL] " << __FILE__ << ":" << __LINE__ << ": " #cond "\n";  \
        }                                                                              \
    } while (0)

#define EXPECT_EQ(actual, expected)                                                    \
    do {                                                                               \
        ++testChecks();                                                                \
        if (!((actual) == (expected))) {                                               \
            ++testFailures();                                                          \
            std::cerr << "[FAIL] " << __FILE__ << ":" << __LINE__                      \
                      << ": expected (" << (expected) << "), got (" << (actual) << ")\n"; \
        }                                                                              \
    } while (0)

#define EXPECT_THROW(expr, excType)                                                    \
    do {                                                                               \
        ++testChecks();                                                                \
        bool caught = false;                                                           \
        try {                                                                          \
            (void)(expr);                                                              \
        } catch (const excType&) {                                                     \
            caught = true;                                                             \
        } catch (...) {                                                                \
        }                                                                              \
        if (!caught) {                                                                 \
            ++testFailures();                                                          \
            std::cerr << "[FAIL] " << __FILE__ << ":" << __LINE__                      \
                      << ": expected exception " #excType " from " #expr "\n";         \
        }                                                                              \
    } while (0)

inline int testSummary(const std::string& name) {
    if (testFailures() == 0) {
        std::cout << "[PASS] " << name << " (" << testChecks() << " checks)\n";
        return 0;
    }
    std::cerr << "[FAIL] " << name << " (" << testFailures() << " / " << testChecks()
              << " failed)\n";
    return 1;
}
