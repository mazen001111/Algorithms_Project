// Task 2 - Domino Tiling
// Required technique: Brute Force
// Official function:  tileDominoes(n: int, missing1: (row, col), missing2: (row, col))
//                         -> (possible: bool, dominoes: (row, col)[])
// Owner: Student 2 (see README.md)
//
// Problem constraints (from the specification):
//   - n x n chessboard, 2 <= n <= 8, zero-based row and column indices.
//   - The two missing squares have opposite colors, i.e. (row + col) % 2 differs.
//
// Representation decisions:
//   - BoardCell is a zero-based (row, col) square.
//   - Each Domino lists the two adjacent squares it covers, so `dominoes`
//     is the official list of (row, col) pairs grouped two by two.
//   - When possible == false, dominoes is empty.
#pragma once

#include <string>
#include <vector>

constexpr int kDominoMinBoardSize = 2;
constexpr int kDominoMaxBoardSize = 8;

struct BoardCell {
    int row = 0;
    int col = 0;
};

inline bool operator==(const BoardCell& a, const BoardCell& b) {
    return a.row == b.row && a.col == b.col;
}

struct Domino {
    BoardCell first;
    BoardCell second;
};

inline bool operator==(const Domino& a, const Domino& b) {
    return a.first == b.first && a.second == b.second;
}

struct DominoTilingResult {
    bool possible = false;
    std::vector<Domino> dominoes;
};

// Core algorithm (Brute Force). No console input/output allowed inside.
DominoTilingResult tileDominoes(int n, BoardCell missing1, BoardCell missing2);

// Output formatting helper, shared by custom input and tests.
std::string formatDominoTilingResult(const DominoTilingResult& result);

// Custom input mode.
void runTask2CustomInput();

// Automated testing mode (defined in tests/task2_tests.cpp).
void runTask2Tests();

// Task submenu.
void runTask2();
