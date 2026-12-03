// Task 8 - Colored Tromino Tiling
// Required technique: Divide and Conquer
// Official function:  tileTromino(n: int, missingRow: int, missingCol: int) -> tiles: Tromino[]
// Owner: Student 8 (see README.md)
//
// Problem constraints (from the specification):
//   - Board of size 2^n x 2^n with n > 1, and exactly one missing square.
//   - Only three colors; no two trominoes sharing an edge may have the same color.
//
// Representation decisions:
//   - Rows and columns are zero-based: 0 .. 2^n - 1.
//   - A Tromino stores the three squares it covers and its color (0, 1 or 2).
//   - kMaxTrominoN is a PRACTICAL limit for console input/output only (the board
//     has 4^n squares). It is not part of the specification; the owner may change it.
#pragma once

#include <array>
#include <string>
#include <vector>

constexpr int kMinTrominoN = 2;  // n > 1
constexpr int kMaxTrominoN = 6;  // practical limit, see note above
constexpr int kTrominoColorCount = 3;

struct TrominoCell {
    int row = 0;
    int col = 0;
};

inline bool operator==(const TrominoCell& a, const TrominoCell& b) {
    return a.row == b.row && a.col == b.col;
}

struct Tromino {
    std::array<TrominoCell, 3> cells{};
    int color = 0;  // 0 .. kTrominoColorCount - 1
};

inline bool operator==(const Tromino& a, const Tromino& b) {
    return a.cells == b.cells && a.color == b.color;
}

struct TrominoTilingResult {
    std::vector<Tromino> tiles;
};

// Core algorithm (Divide and Conquer). No console input/output allowed inside.
TrominoTilingResult tileTromino(int n, int missingRow, int missingCol);

// Output formatting helper, shared by custom input and tests.
std::string formatTrominoTilingResult(const TrominoTilingResult& result);

// Custom input mode.
void runTask8CustomInput();

// Automated testing mode (defined in tests/task8_tests.cpp).
void runTask8Tests();

// Task submenu.
void runTask8();
