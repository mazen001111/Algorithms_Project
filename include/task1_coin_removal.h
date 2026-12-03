// Task 1 - Coin Removal | Technique: Greedy | Owner: Student 1
// Official: removeCoins(n, coins) -> (possible, flips)
//   coins: each 'H' or 'T'  (n = coins.size())
//   flips: zero-based positions of the removed coins, in removal order
#pragma once

#include <string>
#include <vector>

struct CoinRemovalResult {
    bool possible = false;
    std::vector<int> flips;
};

CoinRemovalResult removeCoins(const std::vector<char>& coins);        // the algorithm
std::string formatCoinRemovalResult(const CoinRemovalResult& result);  // result -> text

void runTask1CustomInput();
void runTask1Tests();  // in tests/task1_tests.cpp
void runTask1();       // task menu
