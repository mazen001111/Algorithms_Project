// Automated tests for Task 4 - Point Coloring.
// Owner: Student 4.
//
// How to complete:
//   1. Replace the placeholder inputs with meaningful cases (at least three).
//   2. Fill `expected` ONLY with results you have verified by hand.
//      A test with expected == std::nullopt is reported as PENDING.
//   3. Many colorings can be valid, so consider replacing the exact comparison in
//      resultsMatch() with a checker that verifies every horizontal and vertical
//      line is balanced (counts equal or differ by one).

#include <optional>
#include <string>
#include <vector>

#include "task4_point_coloring.h"
#include "utils/test_utils.h"

namespace {

struct PointColoringTestCase {
    std::string description;
    std::vector<Point> points;
    std::optional<PointColoringResult> expected;  // std::nullopt => PENDING
};

std::vector<PointColoringTestCase> buildTestCases() {
    // TODO(Student 4): Add verified expected results.
    return {
        {"Placeholder: single point", {{0, 0}}, std::nullopt},
        {"Placeholder: 2 x 2 grid", {{0, 0}, {0, 1}, {1, 0}, {1, 1}}, std::nullopt},
        {"Placeholder: points on one row", {{0, 0}, {1, 0}, {2, 0}, {3, 0}, {4, 0}}, std::nullopt},
    };
}

bool resultsMatch(const PointColoringResult& expected, const PointColoringResult& actual) {
    // TODO(Student 4): Replace with a balance validator if several answers are valid.
    return expected.colors == actual.colors;
}

std::string formatInput(const PointColoringTestCase& test) {
    std::string text = "points = [";
    for (std::size_t i = 0; i < test.points.size(); ++i) {
        if (i > 0) {
            text += ", ";
        }
        text += "(" + std::to_string(test.points[i].x) + "," + std::to_string(test.points[i].y) + ")";
    }
    return text + "]";
}

}  // namespace

void runTask4Tests() {
    utils::printTestHeader("POINT COLORING TESTS");
    utils::TestSummary summary;

    const std::vector<PointColoringTestCase> tests = buildTestCases();
    for (std::size_t i = 0; i < tests.size(); ++i) {
        const PointColoringTestCase& test = tests[i];
        const PointColoringResult actual = colorPoints(test.points);

        std::string expectedText = utils::kExpectedNotDefined;
        utils::TestStatus status = utils::TestStatus::Pending;
        if (test.expected) {
            expectedText = formatPointColoringResult(*test.expected);
            status = utils::statusFrom(resultsMatch(*test.expected, actual));
        }

        utils::reportTestResult(summary, static_cast<int>(i + 1), test.description,
                                formatInput(test), expectedText,
                                formatPointColoringResult(actual), status);
    }

    utils::printTestSummary(summary);
}
