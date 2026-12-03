// Shared helpers for the automated test runners in tests/.
//
// Each tests/taskN_tests.cpp builds its own test cases, calls the real algorithm,
// and uses these helpers to print a uniform PASS / FAIL / PENDING report and summary.
//
// PENDING means the test case has no verified expected result yet. Task owners
// replace PENDING cases with verified expected results as they implement their task.
//
// Shared file - changes here affect all eight tasks. Coordinate with the team first.
#pragma once

#include <string>

namespace utils {

enum class TestStatus {
    Pass,
    Fail,
    Pending  // expected result not defined yet
};

struct TestSummary {
    int total = 0;
    int passed = 0;
    int failed = 0;
    int pending = 0;
};

// Text shown in the "Expected:" line while a test has no verified expected result.
extern const char* const kExpectedNotDefined;

// Converts a comparison outcome into PASS / FAIL.
TestStatus statusFrom(bool passed);

// Prints the "===== <TITLE> =====" header of a test run.
void printTestHeader(const std::string& title);

// Prints one test block and records its status in the summary.
void reportTestResult(TestSummary& summary,
                      int testNumber,
                      const std::string& description,
                      const std::string& input,
                      const std::string& expected,
                      const std::string& actual,
                      TestStatus status);

// Prints the final totals.
void printTestSummary(const TestSummary& summary);

}  // namespace utils
