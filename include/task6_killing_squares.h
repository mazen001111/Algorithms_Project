// Task 6 - Killing Squares
// Required technique: Dynamic Programming
// Official function:  breakAllSquares(n: int) -> removedToothpicks: (row, col)[]
// Owner: Student 6 (see README.md)
//
// Representation decisions:
//   The official output is a list of (row, col) toothpicks. A (row, col) pair alone
//   is ambiguous (horizontal or vertical?), so each Toothpick also stores its
//   orientation. On an n x n board (grid points 0..n in each direction):
//     - Horizontal toothpick (row, col): joins grid points (row, col) and (row, col + 1).
//       Valid for 0 <= row <= n and 0 <= col <= n - 1.
//       It is the TOP edge of unit square (row, col) (or the bottom edge when row == n).
//     - Vertical toothpick (row, col): joins grid points (row, col) and (row + 1, col).
//       Valid for 0 <= row <= n - 1 and 0 <= col <= n.
//       It is the LEFT edge of unit square (row, col) (or the right edge when col == n).
//   kMaxKillingSquaresN is a PRACTICAL limit for console input only; it is not part
//   of the specification and the owner may change it.
#pragma once

#include <string>
#include <vector>

constexpr int kMinKillingSquaresN = 1;
constexpr int kMaxKillingSquaresN = 10;  // practical limit, see note above

enum class ToothpickOrientation {
    Horizontal,
    Vertical
};

struct Toothpick {
    ToothpickOrientation orientation = ToothpickOrientation::Horizontal;
    int row = 0;
    int col = 0;
};

inline bool operator==(const Toothpick& a, const Toothpick& b) {
    return a.orientation == b.orientation && a.row == b.row && a.col == b.col;
}

struct KillingSquaresResult {
    std::vector<Toothpick> removedToothpicks;
};

// Core algorithm (Dynamic Programming). No console input/output allowed inside.
KillingSquaresResult breakAllSquares(int n);

// Output formatting helper, shared by custom input and tests.
std::string formatKillingSquaresResult(const KillingSquaresResult& result);

// Custom input mode.
void runTask6CustomInput();

// Automated testing mode (defined in tests/task6_tests.cpp).
void runTask6Tests();

// Task submenu.
void runTask6();
