#include "utils/test_utils.h"

#include <iostream>

#include "utils/console_utils.h"

namespace utils {

const char* const kExpectedNotDefined = "(not defined yet - TODO)";

namespace {

const char* statusText(TestStatus status) {
    switch (status) {
        case TestStatus::Pass:
            return "PASS";
        case TestStatus::Fail:
            return "FAIL";
        case TestStatus::Pending:
        default:
            return "PENDING (no verified expected result yet)";
    }
}

}  // namespace

TestStatus statusFrom(bool passed) {
    return passed ? TestStatus::Pass : TestStatus::Fail;
}

void printTestHeader(const std::string& title) {
    printBanner(title);
}

void reportTestResult(TestSummary& summary,
                      int testNumber,
                      const std::string& description,
                      const std::string& input,
                      const std::string& expected,
                      const std::string& actual,
                      TestStatus status) {
    if (testNumber > 1) {
        std::cout << '\n';
        printSeparator('-');
        std::cout << '\n';
    }

    std::cout << "Running Test " << testNumber << "... " << description << '\n'
              << "Input:    " << input << '\n'
              << "Expected: " << expected << '\n'
              << "Actual:   " << actual << '\n'
              << "Status:   " << statusText(status) << '\n';

    ++summary.total;
    switch (status) {
        case TestStatus::Pass:
            ++summary.passed;
            break;
        case TestStatus::Fail:
            ++summary.failed;
            break;
        case TestStatus::Pending:
            ++summary.pending;
            break;
    }
}

void printTestSummary(const TestSummary& summary) {
    std::cout << '\n';
    printSeparator('=');
    std::cout << "Test Summary\n\n"
              << "Total Tests: " << summary.total << '\n'
              << "Passed:      " << summary.passed << '\n'
              << "Failed:      " << summary.failed << '\n'
              << "Pending:     " << summary.pending << '\n';
    printSeparator('=');
}

}  // namespace utils
