// Tests for Task 1 - Coin Removal (Student 1)
// Write the verified expected output in place of "" (empty = PENDING).
// It must match formatCoinRemovalResult() exactly, e.g. "possible = true, flips = [1, 4, 0]".

#include "task1_coin_removal.h"
#include "utils/test_utils.h"

void runTask1Tests() {
    utils::printTestHeader("COIN REMOVAL TESTS");
    utils::TestSummary summary;

    // Test 1: example row from the project statement
    utils::checkTest(summary, 1, "coins = THHTHH", "",
                     formatCoinRemovalResult(removeCoins(6, {'T', 'H', 'H', 'T', 'H', 'H'})));

    // Test 2: TODO(Student 1) replace with your own case
    utils::checkTest(summary, 2, "coins = H", "",
                     formatCoinRemovalResult(removeCoins(1, {'H'})));

    // Test 3: TODO(Student 1) replace with your own case
    utils::checkTest(summary, 3, "coins = TTT", "",
                     formatCoinRemovalResult(removeCoins(3, {'T', 'T', 'T'})));

    utils::printTestSummary(summary);
}
