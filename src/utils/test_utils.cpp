#include "utils/test_utils.h"

#include <iostream>

#include "utils/console_utils.h"

namespace utils {

void printTestHeader(const std::string& title) {
    printBanner(title);
}

void checkTest(TestSummary& summary, int number, const std::string& input,
               const std::string& expected, const std::string& actual) {
    if (number > 1) {
        std::cout << '\n';
        printSeparator('-');
        std::cout << '\n';
    }

    std::string status;
    if (expected.empty()) {
        status = "PENDING (no verified expected result yet)";
        summary.pending++;
    } else if (expected == actual) {
        status = "PASS";
        summary.passed++;
    } else {
        status = "FAIL";
        summary.failed++;
    }
    summary.total++;

    std::cout << "Running Test " << number << "...\n"
              << "Input:    " << input << '\n'
              << "Expected: " << (expected.empty() ? "(not defined yet - TODO)" : expected) << '\n'
              << "Actual:   " << actual << '\n'
              << "Status:   " << status << '\n';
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
