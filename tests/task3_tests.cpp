// Automated tests for Task 3 - Security Switches.
// Owner: Student 3.
//
// How to complete:
//   1. Replace the placeholder inputs with meaningful cases (at least three).
//   2. Fill `expected` ONLY with results you have verified by hand.
//      A test with expected == std::nullopt is reported as PENDING.
//   3. Optionally also replay `toggles` to check every move is legal.

#include <optional>
#include <string>
#include <vector>

#include "task3_security_switches.h"
#include "utils/test_utils.h"

namespace {

struct SwitchesTestCase {
    std::string description;
    int n;
    std::optional<SwitchesResult> expected;  // std::nullopt => PENDING
};

std::vector<SwitchesTestCase> buildTestCases() {
    // TODO(Student 3): Add verified expected results.
    return {
        {"Placeholder: one switch", 1, std::nullopt},
        {"Placeholder: two switches", 2, std::nullopt},
        {"Placeholder: three switches", 3, std::nullopt},
    };
}

bool resultsMatch(const SwitchesResult& expected, const SwitchesResult& actual) {
    return expected.minMoves == actual.minMoves && expected.toggles == actual.toggles;
}

}  // namespace

void runTask3Tests() {
    utils::printTestHeader("SECURITY SWITCHES TESTS");
    utils::TestSummary summary;

    const std::vector<SwitchesTestCase> tests = buildTestCases();
    for (std::size_t i = 0; i < tests.size(); ++i) {
        const SwitchesTestCase& test = tests[i];
        const SwitchesResult actual = turnOffSwitches(test.n);

        std::string expectedText = utils::kExpectedNotDefined;
        utils::TestStatus status = utils::TestStatus::Pending;
        if (test.expected) {
            expectedText = formatSwitchesResult(*test.expected);
            status = utils::statusFrom(resultsMatch(*test.expected, actual));
        }

        utils::reportTestResult(summary, static_cast<int>(i + 1), test.description,
                                "n = " + std::to_string(test.n), expectedText,
                                formatSwitchesResult(actual), status);
    }

    utils::printTestSummary(summary);
}
