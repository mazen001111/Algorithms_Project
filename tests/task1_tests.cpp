// Automated tests for Task 1 - Coin Removal.
// Owner: Student 1.
//
// How to complete:
//   1. Replace the placeholder inputs with meaningful cases (at least three).
//   2. Fill `expected` ONLY with results you have verified by hand.
//      A test with expected == std::nullopt is reported as PENDING.
//   3. Several removal sequences can be valid, so consider replacing the exact
//      comparison in resultsMatch() with a checker that replays the sequence.

#include <optional>
#include <string>
#include <vector>

#include "task1_coin_removal.h"
#include "utils/test_utils.h"

namespace {

struct CoinRemovalTestCase {
    std::string description;
    std::vector<char> coins;
    std::optional<CoinRemovalResult> expected;  // std::nullopt => PENDING
};

std::vector<CoinRemovalTestCase> buildTestCases() {
    // TODO(Student 1): Add verified expected results.
    return {
        {"Example row from the project statement", {'T', 'H', 'H', 'T', 'H', 'H'}, std::nullopt},
        {"Placeholder: single heads-up coin", {'H'}, std::nullopt},
        {"Placeholder: all tails", {'T', 'T', 'T'}, std::nullopt},
    };
}

bool resultsMatch(const CoinRemovalResult& expected, const CoinRemovalResult& actual) {
    // TODO(Student 1): Replace with a sequence validator if several answers are valid.
    return expected.possible == actual.possible && expected.flips == actual.flips;
}

std::string formatInput(const CoinRemovalTestCase& test) {
    return "coins = " + std::string(test.coins.begin(), test.coins.end());
}

}  // namespace

void runTask1Tests() {
    utils::printTestHeader("COIN REMOVAL TESTS");
    utils::TestSummary summary;

    const std::vector<CoinRemovalTestCase> tests = buildTestCases();
    for (std::size_t i = 0; i < tests.size(); ++i) {
        const CoinRemovalTestCase& test = tests[i];
        const CoinRemovalResult actual = removeCoins(test.coins);

        std::string expectedText = utils::kExpectedNotDefined;
        utils::TestStatus status = utils::TestStatus::Pending;
        if (test.expected) {
            expectedText = formatCoinRemovalResult(*test.expected);
            status = utils::statusFrom(resultsMatch(*test.expected, actual));
        }

        utils::reportTestResult(summary, static_cast<int>(i + 1), test.description,
                                formatInput(test), expectedText,
                                formatCoinRemovalResult(actual), status);
    }

    utils::printTestSummary(summary);
}
