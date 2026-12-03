// Automated tests for Task 6 - Killing Squares.
// Owner: Student 6.
//
// How to complete:
//   1. Replace the placeholder inputs with meaningful cases (at least three).
//   2. Fill `expected` ONLY with results you have verified by hand.
//      A test with expected == std::nullopt is reported as PENDING.
//   3. Several minimum sets can be valid, so consider replacing the exact comparison
//      in resultsMatch() with a checker (same minimum size, and every square of every
//      size has at least one removed toothpick on its boundary).

#include <optional>
#include <string>
#include <vector>

#include "task6_killing_squares.h"
#include "utils/test_utils.h"

namespace {

struct KillingSquaresTestCase {
    std::string description;
    int n;
    std::optional<KillingSquaresResult> expected;  // std::nullopt => PENDING
};

std::vector<KillingSquaresTestCase> buildTestCases() {
    // TODO(Student 6): Add verified expected results.
    return {
        {"Placeholder: 1 x 1 board", 1, std::nullopt},
        {"Placeholder: 2 x 2 board", 2, std::nullopt},
        {"Placeholder: 4 x 4 board (statement figure)", 4, std::nullopt},
    };
}

bool resultsMatch(const KillingSquaresResult& expected, const KillingSquaresResult& actual) {
    // TODO(Student 6): Replace with a validator if several answers are valid.
    return expected.removedToothpicks == actual.removedToothpicks;
}

}  // namespace

void runTask6Tests() {
    utils::printTestHeader("KILLING SQUARES TESTS");
    utils::TestSummary summary;

    const std::vector<KillingSquaresTestCase> tests = buildTestCases();
    for (std::size_t i = 0; i < tests.size(); ++i) {
        const KillingSquaresTestCase& test = tests[i];
        const KillingSquaresResult actual = breakAllSquares(test.n);

        std::string expectedText = utils::kExpectedNotDefined;
        utils::TestStatus status = utils::TestStatus::Pending;
        if (test.expected) {
            expectedText = formatKillingSquaresResult(*test.expected);
            status = utils::statusFrom(resultsMatch(*test.expected, actual));
        }

        utils::reportTestResult(summary, static_cast<int>(i + 1), test.description,
                                "n = " + std::to_string(test.n), expectedText,
                                formatKillingSquaresResult(actual), status);
    }

    utils::printTestSummary(summary);
}
