#include "utils/test_utils.h"

#include <iostream>

#include "utils/console_utils.h"

namespace utils {

void printTestHeader(const string& title) {
    printBanner(title);
}

void checkTest(TestSummary& summary, int number, const string& input,
               const string& expected, const string& actual) {
    if (number > 1) {
        cout << '\n';
        printSeparator('-');
        cout << '\n';
    }

    string status;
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

    cout << "Running Test " << number << "...\n"
         << "Input:    " << input << '\n'
         << "Expected: " << (expected.empty() ? "(not defined yet - TODO)" : expected) << '\n'
         << "Actual:   " << actual << '\n'
         << "Status:   " << status << '\n';
}

void printTestSummary(const TestSummary& summary) {
    cout << '\n';
    printSeparator('=');
    cout << "Test Summary\n\n"
         << "Total Tests: " << summary.total << '\n'
         << "Passed:      " << summary.passed << '\n'
         << "Failed:      " << summary.failed << '\n'
         << "Pending:     " << summary.pending << '\n';
    printSeparator('=');
}

}  // namespace utils
