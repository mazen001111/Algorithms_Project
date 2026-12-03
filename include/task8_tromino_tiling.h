// Task 8 - Colored Tromino Tiling | Technique: Divide and Conquer | Owner: Kevin Osama Ayed
// Official: tileTromino(n: int, missingRow: int, missingCol: int) -> tiles: Tromino[]
//   board is 2^n x 2^n, n > 1, zero-based (row, col)
//   each Tromino = its 3 squares + a color 0, 1 or 2
//   trominoes sharing an edge must have different colors
#pragma once

#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct TrominoCell {
    int row;
    int col;
};

struct Tromino {
    TrominoCell cells[3];
    int color;
};

vector<Tromino> tileTromino(int n, int missingRow, int missingCol);  // the algorithm
string formatTiles(const vector<Tromino>& tiles);              // result -> text

void runTask8CustomInput();
void runTask8Tests();  // in tests/task8_tests.cpp
void runTask8();       // task menu
