// Tests for Task 4 - Point Coloring (Student 4)
// Write the verified expected output in place of "" (empty = PENDING).
// It must match formatPointColoringResult() exactly, e.g. "colors = [B, W]".

#include "task4_point_coloring.h"
#include "utils/test_utils.h"

void runTask4Tests() {
    utils::printTestHeader("POINT COLORING TESTS");
    utils::TestSummary summary;

    // Test 1: TODO(Student 4)
    utils::checkTest(summary, 1, "points = (0,0)", "",
                     formatPointColoringResult(colorPoints({{0, 0}})));

    // Test 2: TODO(Student 4)
    utils::checkTest(summary, 2, "points = (0,0) (0,1) (1,0) (1,1)", "",
                     formatPointColoringResult(colorPoints({{0, 0}, {0, 1}, {1, 0}, {1, 1}})));

    // Test 3: TODO(Student 4)
    utils::checkTest(summary, 3, "points = (0,0) (1,0) (2,0) (3,0) (4,0)", "",
                     formatPointColoringResult(colorPoints({{0, 0}, {1, 0}, {2, 0}, {3, 0}, {4, 0}})));

    utils::printTestSummary(summary);
}
