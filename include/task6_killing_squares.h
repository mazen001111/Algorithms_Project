// Task 6 - Killing Squares | Technique: Dynamic Programming | Owner: Ahmed Waleed Hussien
// Official: breakAllSquares(n: int) -> removedToothpicks: (row, col)[]
//   (row, col) alone can't say if a toothpick is horizontal or vertical, so we add it:
//   horizontal (row, col) = top edge of unit square (row, col)   row 0..n, col 0..n-1
//   vertical   (row, col) = left edge of unit square (row, col)  row 0..n-1, col 0..n
#pragma once

#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Toothpick {
    int row;
    int col;
    bool horizontal;  // true = horizontal, false = vertical
};

vector<Toothpick> breakAllSquares(int n);                              // the algorithm
string formatToothpicks(const vector<Toothpick>& removedToothpicks);  // result -> text

void runTask6CustomInput();
void runTask6Tests();  // in tests/task6_tests.cpp
void runTask6();       // task menu
