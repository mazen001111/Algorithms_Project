// Automated tests for Task 8 - Colored Tromino Tiling.
// Owner: Student 8.
//
// How to complete:
//   1. Replace the placeholder inputs with meaningful cases (at least three).
//   2. Fill `expected` ONLY with results you have verified by hand.
//      A test with expected == std::nullopt is reported as PENDING.
//   3. Many tilings can be valid, so consider replacing the exact comparison in
//      resultsMatch() with a checker (every square except the missing one covered
//      exactly once, each tile is an L shape, colors in 0..2, and edge-sharing
//      tiles have different colors).

#include <optional>
#include <string>
#include <vector>

#include "task8_tromino_tiling.h"
#include "utils/test_utils.h"

namespace {

struct TrominoTestCase {
    std::string description;
    int n;
    int missingRow;
    int missingCol;
    std::optional<TrominoTilingResult> expected;  // std::nullopt => PENDING
};

std::vector<TrominoTestCase> buildTestCases() {
    // TODO(Student 8): Add verified expected results.
    return {
        {"Placeholder: 4 x 4 board, corner missing", 2, 0, 0, std::nullopt},
        {"Placeholder: 4 x 4 board, inner square missing", 2, 1, 2, std::nullopt},
        {"Placeholder: 8 x 8 board", 3, 5, 6, std::nullopt},
    };
}

bool resultsMatch(const TrominoTilingResult& expected, const TrominoTilingResult& actual) {
    // TODO(Student 8): Replace with a tiling validator if several answers are valid.
    return expected.tiles == actual.tiles;
}

std::string formatInput(const TrominoTestCase& test) {
    return "n = " + std::to_string(test.n) + ", missingRow = " + std::to_string(test.missingRow) +
           ", missingCol = " + std::to_string(test.missingCol);
}

}  // namespace

void runTask8Tests() {
    utils::printTestHeader("TROMINO TILING TESTS");
    utils::TestSummary summary;

    const std::vector<TrominoTestCase> tests = buildTestCases();
    for (std::size_t i = 0; i < tests.size(); ++i) {
        const TrominoTestCase& test = tests[i];
        const TrominoTilingResult actual = tileTromino(test.n, test.missingRow, test.missingCol);

        std::string expectedText = utils::kExpectedNotDefined;
        utils::TestStatus status = utils::TestStatus::Pending;
        if (test.expected) {
            expectedText = formatTrominoTilingResult(*test.expected);
            status = utils::statusFrom(resultsMatch(*test.expected, actual));
        }

        utils::reportTestResult(summary, static_cast<int>(i + 1), test.description,
                                formatInput(test), expectedText,
                                formatTrominoTilingResult(actual), status);
    }

    utils::printTestSummary(summary);
}
