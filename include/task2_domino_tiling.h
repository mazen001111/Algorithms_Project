// Task 2 - Domino Tiling | Technique: Brute Force | Owner: Mohamed Ahmed Amin
// Official: tileDominoes(n: int, missing1: (row, col), missing2: (row, col))
//               -> (possible: bool, dominoes: (row, col)[])
//   n x n board, 2 <= n <= 8, zero-based (row, col)
//   the two missing squares have opposite colors
//   each Domino = the two squares it covers
#pragma once

#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct BoardCell {
    int row;
    int col;
};

struct Domino {
    BoardCell first;
    BoardCell second;
};

struct DominoTilingResult {
    bool possible = false;
    vector<Domino> dominoes;
};

DominoTilingResult tileDominoes(int n, BoardCell missing1, BoardCell missing2);  // the algorithm
string formatDominoTilingResult(const DominoTilingResult& result);         // result -> text

void runTask2CustomInput();
void runTask2Tests();  // in tests/task2_tests.cpp
void runTask2();       // task menu
