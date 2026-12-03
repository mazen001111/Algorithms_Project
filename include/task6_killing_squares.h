// Task 6 - Killing Squares | Technique: Dynamic Programming | Owner: Student 6
// Official: breakAllSquares(n) -> removedToothpicks: (row, col)[]
//   (row, col) alone can't say if a toothpick is horizontal or vertical, so we add it:
//   horizontal (row, col) = top edge of unit square (row, col)   row 0..n, col 0..n-1
//   vertical   (row, col) = left edge of unit square (row, col)  row 0..n-1, col 0..n
#pragma once

#include <string>
#include <vector>

struct Toothpick {
    bool horizontal = true;  // false = vertical
    int row = 0;
    int col = 0;
};

struct KillingSquaresResult {
    std::vector<Toothpick> removedToothpicks;
};

KillingSquaresResult breakAllSquares(int n);                                 // the algorithm
std::string formatKillingSquaresResult(const KillingSquaresResult& result);  // result -> text

void runTask6CustomInput();
void runTask6Tests();  // in tests/task6_tests.cpp
void runTask6();       // task menu
