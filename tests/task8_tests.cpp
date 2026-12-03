// Tests for Task 8 - Colored Tromino Tiling (Student 8)
// Write the verified expected output in place of "" (empty = PENDING).
// It must match formatTrominoTilingResult() exactly.

#include "task8_tromino_tiling.h"
#include "utils/test_utils.h"

void runTask8Tests() {
    utils::printTestHeader("TROMINO TILING TESTS");
    utils::TestSummary summary;

    // Test 1: TODO(Student 8)
    utils::checkTest(summary, 1, "n = 2, missing (0,0)", "",
                     formatTrominoTilingResult(tileTromino(2, 0, 0)));

    // Test 2: TODO(Student 8)
    utils::checkTest(summary, 2, "n = 2, missing (1,2)", "",
                     formatTrominoTilingResult(tileTromino(2, 1, 2)));

    // Test 3: TODO(Student 8)
    utils::checkTest(summary, 3, "n = 3, missing (5,6)", "",
                     formatTrominoTilingResult(tileTromino(3, 5, 6)));

    utils::printTestSummary(summary);
}
