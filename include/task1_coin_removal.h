// Task 1 - Coin Removal
// Required technique: Greedy
// Official function:  removeCoins(n: int, coins: char[]) -> (possible: bool, flips: int[])
// Owner: Student 1 (see README.md)
//
// Representation decisions:
//   - coins: std::vector<char>, each 'H' (heads up) or 'T' (tails up).
//     n is coins.size(), so it is not passed separately.
//   - flips (official name kept): the removal sequence, i.e. the zero-based
//     positions in the ORIGINAL row of the coins, in the order they are removed.
//   - When possible == false, flips is empty.
#pragma once

#include <string>
#include <vector>

struct CoinRemovalResult {
    bool possible = false;
    std::vector<int> flips;
};

// Core algorithm (Greedy). No console input/output allowed inside.
CoinRemovalResult removeCoins(const std::vector<char>& coins);

// Output formatting helper, shared by custom input and tests.
std::string formatCoinRemovalResult(const CoinRemovalResult& result);

// Custom input mode: reads a row, validates it, runs removeCoins(), prints the result.
void runTask1CustomInput();

// Automated testing mode (defined in tests/task1_tests.cpp).
void runTask1Tests();

// Task submenu.
void runTask1();
