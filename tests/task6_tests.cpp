// Tests for Task 6 - Killing Squares (Student 6)
// Write the verified expected output in place of "" (empty = PENDING).
// It must match formatKillingSquaresResult() exactly.

#include "task6_killing_squares.h"
#include "utils/test_utils.h"

void runTask6Tests() {
    utils::printTestHeader("KILLING SQUARES TESTS");
    utils::TestSummary summary;

    // Test 1: TODO(Student 6)
    utils::checkTest(summary, 1, "n = 1", "", formatKillingSquaresResult(breakAllSquares(1)));

    // Test 2: TODO(Student 6)
    utils::checkTest(summary, 2, "n = 2", "", formatKillingSquaresResult(breakAllSquares(2)));

    // Test 3: 4 x 4 board from the statement figure. TODO(Student 6)
    utils::checkTest(summary, 3, "n = 4", "", formatKillingSquaresResult(breakAllSquares(4)));

    utils::printTestSummary(summary);
}
