#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

// A very small self-written test framework (no external libraries).
//
//   TEST_CASE(functionName, "Readable test name") { ...checks... }
//
// Checks:
//   CHECK(condition)
//   CHECK_EQ(actual, expected)
//   CHECK_NEAR(actual, expected)          for prices (doubles)
//   CHECK_THROWS_AS(statement, ExceptionType)
//   CHECK_CONTAINS(text, part)

#include <cmath>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace testing {

struct TestCase {
    std::string name;
    std::function<void()> body;
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> tests;
    return tests;
}

struct Registrar {
    Registrar(const std::string& name, std::function<void()> body) {
        registry().push_back({name, std::move(body)});
    }
};

class TestFailure : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

inline std::string location(const char* file, int line) {
    return std::string(file) + ":" + std::to_string(line) + ": ";
}

inline int runAllTests() {
    int passed = 0;
    int failed = 0;
    std::cout << "Running " << registry().size() << " tests...\n\n";
    for (const TestCase& test : registry()) {
        try {
            test.body();
            ++passed;
            std::cout << "[PASS] " << test.name << '\n';
        } catch (const TestFailure& failure) {
            ++failed;
            std::cout << "[FAIL] " << test.name << "\n       " << failure.what() << '\n';
        } catch (const std::exception& error) {
            ++failed;
            std::cout << "[FAIL] " << test.name << "\n       unexpected exception: " << error.what() << '\n';
        }
    }
    std::cout << "\n========================================\n";
    std::cout << "Total: " << (passed + failed) << " | Passed: " << passed << " | Failed: " << failed << '\n';
    std::cout << "========================================\n";
    return failed == 0 ? 0 : 1;
}

}  // namespace testing

#define TEST_CASE(function, name)                                              \
    static void function();                                                    \
    static const testing::Registrar function##_registrar(name, function);      \
    static void function()

#define CHECK(condition)                                                                   \
    do {                                                                                   \
        if (!(condition)) {                                                                \
            throw testing::TestFailure(testing::location(__FILE__, __LINE__) +             \
                                       "CHECK failed: " #condition);                       \
        }                                                                                  \
    } while (0)

#define CHECK_EQ(actual, expected)                                                         \
    do {                                                                                   \
        const auto& actualValue = (actual);                                                \
        const auto& expectedValue = (expected);                                            \
        if (!(actualValue == expectedValue)) {                                             \
            std::ostringstream message;                                                    \
            message << testing::location(__FILE__, __LINE__) << "CHECK_EQ failed: "        \
                    << #actual << " == " << #expected << "\n       actual:   ["           \
                    << actualValue << "]\n       expected: [" << expectedValue << "]";     \
            throw testing::TestFailure(message.str());                                     \
        }                                                                                  \
    } while (0)

#define CHECK_NEAR(actual, expected)                                                       \
    do {                                                                                   \
        const double actualValue = (actual);                                               \
        const double expectedValue = (expected);                                           \
        if (std::fabs(actualValue - expectedValue) > 1e-9) {                               \
            std::ostringstream message;                                                    \
            message << testing::location(__FILE__, __LINE__) << "CHECK_NEAR failed: "      \
                    << #actual << " actual " << actualValue << ", expected "               \
                    << expectedValue;                                                      \
            throw testing::TestFailure(message.str());                                     \
        }                                                                                  \
    } while (0)

#define CHECK_THROWS_AS(statement, ExceptionType)                                          \
    do {                                                                                   \
        bool caughtExpected = false;                                                       \
        try {                                                                              \
            statement;                                                                     \
        } catch (const ExceptionType&) {                                                   \
            caughtExpected = true;                                                         \
        } catch (...) {                                                                    \
            throw testing::TestFailure(testing::location(__FILE__, __LINE__) +             \
                                       #statement " threw an unexpected exception type");  \
        }                                                                                  \
        if (!caughtExpected) {                                                             \
            throw testing::TestFailure(testing::location(__FILE__, __LINE__) +             \
                                       #statement " did not throw " #ExceptionType);       \
        }                                                                                  \
    } while (0)

#define CHECK_CONTAINS(text, part)                                                         \
    do {                                                                                   \
        const std::string fullText = (text);                                               \
        const std::string expectedPart = (part);                                           \
        if (fullText.find(expectedPart) == std::string::npos) {                            \
            throw testing::TestFailure(testing::location(__FILE__, __LINE__) +             \
                                       "CHECK_CONTAINS failed: text does not contain \"" + \
                                       expectedPart + "\"");                               \
        }                                                                                  \
    } while (0)

#endif  // TEST_FRAMEWORK_H
