// Tests for Task 1 - Coin Removal (Mazen Hesham)
// Each expected output was checked by hand and by a brute-force solver that tries every
// possible removal order.

#include "task1_coin_removal.h"
#include "utils/test_utils.h"

void runTask1Tests() {
    utils::printTestHeader("COIN REMOVAL TESTS");
    utils::TestSummary summary;

    // Test 1: example row from the project statement. 4 heads (even) -> impossible.
    utils::checkTest(summary, 1, "n = 6, coins = THHTHH",
                     "possible = false, flips = []",
                     formatCoinRemovalResult(removeCoins(6, {'T', 'H', 'H', 'T', 'H', 'H'})));

    // Test 2: 3 heads (odd) -> possible.
    // T H H T H -> H _ T T H -> _ _ T T H -> _ _ T H _ -> _ _ H _ _ -> cleared
    utils::checkTest(summary, 2, "n = 5, coins = THHTH",
                     "possible = true, flips = [1, 0, 4, 3, 2]",
                     formatCoinRemovalResult(removeCoins(5, {'T', 'H', 'H', 'T', 'H'})));

    // Test 3: 3 heads (odd) -> possible. A "most tails neighbours" rule gets stuck here.
    // H H T H -> _ T T H -> _ T H _ -> _ H _ _ -> cleared
    utils::checkTest(summary, 3, "n = 4, coins = HHTH",
                     "possible = true, flips = [0, 3, 2, 1]",
                     formatCoinRemovalResult(removeCoins(4, {'H', 'H', 'T', 'H'})));

    // Test 4: all heads, 5 heads (odd) -> possible.
    // H H H H H -> _ T H H H -> _ H _ T H -> _ _ _ T H -> _ _ _ H _ -> cleared
    utils::checkTest(summary, 4, "n = 5, coins = HHHHH",
                     "possible = true, flips = [0, 2, 1, 4, 3]",
                     formatCoinRemovalResult(removeCoins(5, {'H', 'H', 'H', 'H', 'H'})));

    // Test 5: edge case, a single heads-up coin -> remove it.
    utils::checkTest(summary, 5, "n = 1, coins = H",
                     "possible = true, flips = [0]",
                     formatCoinRemovalResult(removeCoins(1, {'H'})));

    // Test 6: edge case, no heads at all (0 = even) -> no move is possible.
    utils::checkTest(summary, 6, "n = 3, coins = TTT",
                     "possible = false, flips = []",
                     formatCoinRemovalResult(removeCoins(3, {'T', 'T', 'T'})));

    utils::printTestSummary(summary);
}
