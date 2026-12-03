// Automated tests for Task 2 - Domino Tiling.
// Owner: Student 2.
//
// How to complete:
//   1. Replace the placeholder inputs with meaningful cases (at least three).
//   2. Fill `expected` ONLY with results you have verified by hand.
//      A test with expected == std::nullopt is reported as PENDING.
//   3. Many tilings can be valid, so consider replacing the exact comparison in
//      resultsMatch() with a checker (every square covered exactly once, each
//      domino covers two adjacent squares, missing squares stay uncovered).

#include <optional>
#include <string>
#include <vector>

#include "task2_domino_tiling.h"
#include "utils/test_utils.h"

namespace {

struct DominoTestCase {
    std::string description;
    int n;
    BoardCell missing1;
    BoardCell missing2;
    std::optional<DominoTilingResult> expected;  // std::nullopt => PENDING
};

std::vector<DominoTestCase> buildTestCases() {
    // TODO(Student 2): Add verified expected results.
    return {
        {"Example board from the project statement", 4, {0, 0}, {3, 2}, std::nullopt},
        {"Placeholder: smallest board", 2, {0, 0}, {0, 1}, std::nullopt},
        {"Placeholder: largest board", 8, {0, 0}, {7, 0}, std::nullopt},
    };
}

bool resultsMatch(const DominoTilingResult& expected, const DominoTilingResult& actual) {
    // TODO(Student 2): Replace with a tiling validator if several answers are valid.
    return expected.possible == actual.possible && expected.dominoes == actual.dominoes;
}

std::string formatInput(const DominoTestCase& test) {
    return "n = " + std::to_string(test.n) +
           ", missing1 = (" + std::to_string(test.missing1.row) + "," + std::to_string(test.missing1.col) + ")" +
           ", missing2 = (" + std::to_string(test.missing2.row) + "," + std::to_string(test.missing2.col) + ")";
}

}  // namespace

void runTask2Tests() {
    utils::printTestHeader("DOMINO TILING TESTS");
    utils::TestSummary summary;

    const std::vector<DominoTestCase> tests = buildTestCases();
    for (std::size_t i = 0; i < tests.size(); ++i) {
        const DominoTestCase& test = tests[i];
        const DominoTilingResult actual = tileDominoes(test.n, test.missing1, test.missing2);

        std::string expectedText = utils::kExpectedNotDefined;
        utils::TestStatus status = utils::TestStatus::Pending;
        if (test.expected) {
            expectedText = formatDominoTilingResult(*test.expected);
            status = utils::statusFrom(resultsMatch(*test.expected, actual));
        }

        utils::reportTestResult(summary, static_cast<int>(i + 1), test.description,
                                formatInput(test), expectedText,
                                formatDominoTilingResult(actual), status);
    }

    utils::printTestSummary(summary);
}
