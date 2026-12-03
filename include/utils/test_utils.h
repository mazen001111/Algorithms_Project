// Shared helpers for the test files in tests/. (Shared file - ask the team before changing.)
#pragma once

#include <string>

namespace utils {

struct TestSummary {
    int total = 0;
    int passed = 0;
    int failed = 0;
    int pending = 0;
};

// Prints the "===== TITLE =====" header of a test run.
void printTestHeader(const std::string& title);

// Prints one test and counts it in the summary:
//   expected == ""        -> PENDING (no verified expected result yet)
//   expected == actual    -> PASS
//   otherwise             -> FAIL
void checkTest(TestSummary& summary, int number, const std::string& input,
               const std::string& expected, const std::string& actual);

// Prints Total / Passed / Failed / Pending.
void printTestSummary(const TestSummary& summary);

}  // namespace utils
