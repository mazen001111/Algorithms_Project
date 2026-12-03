// Task 1 - Coin Removal | Technique: Greedy | Owner: Mazen Hesham
// Official: removeCoins(n: int, coins: char[]) -> (possible: bool, flips: int[])
//   coins: each 'H' or 'T'
//   flips: zero-based positions of the removed coins, in removal order
#pragma once

#include <string>
#include <vector>

struct CoinRemovalResult {
    bool possible = false;
    std::vector<int> flips;
};

CoinRemovalResult removeCoins(int n, const std::vector<char>& coins);  // the algorithm
std::string formatCoinRemovalResult(const CoinRemovalResult& result);   // result -> text

void runTask1CustomInput();
void runTask1Tests();  // in tests/task1_tests.cpp
void runTask1();       // task menu
