// Task 8 - Colored Tromino Tiling | Technique: Divide and Conquer | Owner: Student 8
// Official: tileTromino(n, missingRow, missingCol) -> tiles
//   board is 2^n x 2^n, n > 1, zero-based (row, col)
//   each Tromino = its 3 squares + a color 0, 1 or 2
//   trominoes sharing an edge must have different colors
#pragma once

#include <string>
#include <vector>

struct TrominoCell {
    int row = 0;
    int col = 0;
};

struct Tromino {
    TrominoCell cells[3];
    int color = 0;
};

struct TrominoTilingResult {
    std::vector<Tromino> tiles;
};

TrominoTilingResult tileTromino(int n, int missingRow, int missingCol);    // the algorithm
std::string formatTrominoTilingResult(const TrominoTilingResult& result);  // result -> text

void runTask8CustomInput();
void runTask8Tests();  // in tests/task8_tests.cpp
void runTask8();       // task menu
