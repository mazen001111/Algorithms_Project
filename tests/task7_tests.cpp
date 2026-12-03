// Automated tests for Task 7 - Poisoned Wine.
// Owner: Student 7.
//
// How to complete:
//   1. Replace the placeholder inputs with meaningful cases (at least three).
//      The specification asks specifically about 10 and 8 testers.
//   2. Fill `expectedPossible` ONLY with answers you have verified by hand.
//      A test with expectedPossible == std::nullopt is reported as PENDING.
//   3. When a plan is possible, also verify it: for every barrel b, simulate which
//      testers die (and on which day) if b is poisoned, check every death happens
//      by the feast, and check plan.decoder returns b. Add that to resultsMatch().

#include <optional>
#include <string>
#include <vector>

#include "task7_poisoned_wine.h"
#include "utils/test_utils.h"

namespace {

struct WineTestCase {
    std::string description;
    int testers;
    std::optional<bool> expectedPossible;  // std::nullopt => PENDING
};

std::vector<WineTestCase> buildTestCases() {
    // TODO(Student 7): Add verified expected results.
    return {
        {"Ten testers (asked in the statement)", 10, std::nullopt},
        {"Eight testers (asked in the statement)", 8, std::nullopt},
        {"Placeholder: one tester", 1, std::nullopt},
    };
}

bool resultsMatch(bool expectedPossible, const WineTestPlan& actual) {
    // TODO(Student 7): Also verify the schedule and decoder (see note 3 above).
    return expectedPossible == actual.possible;
}

}  // namespace

void runTask7Tests() {
    utils::printTestHeader("POISONED WINE TESTS");
    utils::TestSummary summary;

    const std::vector<WineTestCase> tests = buildTestCases();
    for (std::size_t i = 0; i < tests.size(); ++i) {
        const WineTestCase& test = tests[i];
        const WineTestPlan actual = designWineTests(test.testers);

        std::string expectedText = utils::kExpectedNotDefined;
        utils::TestStatus status = utils::TestStatus::Pending;
        if (test.expectedPossible) {
            expectedText = std::string("possible = ") + (*test.expectedPossible ? "true" : "false");
            status = utils::statusFrom(resultsMatch(*test.expectedPossible, actual));
        }

        utils::reportTestResult(summary, static_cast<int>(i + 1), test.description,
                                "testers = " + std::to_string(test.testers), expectedText,
                                formatWineTestPlan(actual), status);
    }

    utils::printTestSummary(summary);
}
