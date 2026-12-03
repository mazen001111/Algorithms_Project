// Tests for Task 2 - Domino Tiling (Student 2)
// Write the verified expected output in place of "" (empty = PENDING).
// It must match formatDominoTilingResult() exactly.

#include "task2_domino_tiling.h"
#include "utils/test_utils.h"

void runTask2Tests() {
    utils::printTestHeader("DOMINO TILING TESTS");
    utils::TestSummary summary;

    // Test 1: example board from the project statement
    utils::checkTest(summary, 1, "n = 4, missing (0,0) and (3,2)", "",
                     formatDominoTilingResult(tileDominoes(4, {0, 0}, {3, 2})));

    // Test 2: TODO(Student 2) replace with your own case
    utils::checkTest(summary, 2, "n = 2, missing (0,0) and (0,1)", "",
                     formatDominoTilingResult(tileDominoes(2, {0, 0}, {0, 1})));

    // Test 3: TODO(Student 2) replace with your own case
    utils::checkTest(summary, 3, "n = 8, missing (0,0) and (7,0)", "",
                     formatDominoTilingResult(tileDominoes(8, {0, 0}, {7, 0})));

    utils::printTestSummary(summary);
}
