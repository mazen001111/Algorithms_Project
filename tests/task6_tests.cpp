// Tests for Task 6 - Killing Squares (Ahmed Waleed Hussien)
// H(r,c) = horizontal toothpick on line r between columns c and c+1;
// V(r,c) = vertical toothpick in column line c between rows r and r+1. Everything is zero-based.
//
// Tests 1-4 compare the exact list (each board is drawn under its test and was checked by hand:
// every square of every size has a missing toothpick). Tests 5-7 use two independent checkers:
//   - allSquaresBroken() looks at every square of every size and checks that at least one
//     toothpick of its boundary is removed;
//   - smallerSetExists() is an exhaustive search (no DP): it tries every set with one toothpick
//     fewer, branching on the toothpicks of an intact square (squares that share no toothpick
//     give a lower bound that cuts hopeless branches). If none works, the answer is minimal.

#include "task6_killing_squares.h"
#include "utils/test_utils.h"

#include <vector>

namespace {

// Every square of the board as the list of ids of its boundary toothpicks.
// Horizontal (r, c) -> r * n + c; vertical (r, c) -> n(n+1) + r(n+1) + c.
vector<vector<int>> allSquares(int n) {
    vector<vector<int>> squares;
    for (int side = 1; side <= n; side++) {
        for (int r = 0; r + side <= n; r++) {
            for (int c = 0; c + side <= n; c++) {
                vector<int> edges;
                for (int i = 0; i < side; i++) {
                    edges.push_back(r * n + c + i);                                // top
                    edges.push_back((r + side) * n + c + i);                       // bottom
                    edges.push_back(n * (n + 1) + (r + i) * (n + 1) + c);          // left
                    edges.push_back(n * (n + 1) + (r + i) * (n + 1) + c + side);   // right
                }
                squares.push_back(edges);
            }
        }
    }
    return squares;
}

int toothpickId(int n, const Toothpick& t) {
    return t.horizontal ? t.row * n + t.col : n * (n + 1) + t.row * (n + 1) + t.col;
}

// Index of a square whose boundary is complete, or -1 if every square is broken.
int findIntactSquare(const vector<vector<int>>& squares, const vector<bool>& removed) {
    for (size_t i = 0; i < squares.size(); i++) {
        bool broken = false;
        for (int id : squares[i]) {
            if (removed[id]) { broken = true; break; }
        }
        if (!broken) return static_cast<int>(i);
    }
    return -1;
}

bool allSquaresBroken(int n, const vector<Toothpick>& removedToothpicks) {
    vector<bool> removed(2 * n * (n + 1), false);
    for (const Toothpick& t : removedToothpicks) {
        bool onBoard = t.horizontal ? (t.row >= 0 && t.row <= n && t.col >= 0 && t.col < n)
                                    : (t.row >= 0 && t.row < n && t.col >= 0 && t.col <= n);
        if (!onBoard) return false;
        removed[toothpickId(n, t)] = true;
    }
    return findIntactSquare(allSquares(n), removed) < 0;
}

// Exhaustive search: can every square be broken by removing at most `budget` more toothpicks?
// Some toothpick of an intact square must be removed, so trying each one covers every case.
// Lower bound used to cut the search: intact squares that share no toothpick need one removal
// each, so if more than `budget` of them are found greedily, the budget is not enough.
int disjointIntactSquares(const vector<vector<int>>& squares, const vector<bool>& removed) {
    vector<bool> used(removed.size(), false);
    int count = 0;
    for (const vector<int>& square : squares) {
        bool usable = true;
        for (int id : square) {
            if (removed[id] || used[id]) { usable = false; break; }
        }
        if (!usable) continue;
        for (int id : square) used[id] = true;
        count++;
    }
    return count;
}

bool canBreakAll(const vector<vector<int>>& squares, vector<bool>& removed, int budget) {
    int intact = findIntactSquare(squares, removed);
    if (intact < 0) return true;
    if (budget == 0 || disjointIntactSquares(squares, removed) > budget) return false;
    for (int id : squares[intact]) {
        removed[id] = true;
        bool ok = canBreakAll(squares, removed, budget - 1);
        removed[id] = false;
        if (ok) return true;
    }
    return false;
}

bool smallerSetExists(int n, int size) {
    if (size == 0) return false;
    vector<bool> removed(2 * n * (n + 1), false);
    return canBreakAll(allSquares(n), removed, size - 1);
}

string verify(int n, bool checkMinimum) {
    vector<Toothpick> result = breakAllSquares(n);
    string text = string("all squares broken = ") + (allSquaresBroken(n, result) ? "true" : "false") +
                  ", removed = " + to_string(result.size());
    if (checkMinimum) {
        text += string(", smaller set exists = ") +
                (smallerSetExists(n, static_cast<int>(result.size())) ? "true" : "false");
    }
    return text;
}

}  // namespace

void runTask6Tests() {
    utils::printTestHeader("KILLING SQUARES TESTS");
    utils::TestSummary summary;

    // Test 1: one square; removing any one of its 4 toothpicks breaks it.
    //   +---+
    //   |   |
    //   +   +
    utils::checkTest(summary, 1, "n = 1",
                     "removed = 1, toothpicks = [H(1,0)]",
                     formatToothpicks(breakAllSquares(1)));

    // Test 2: 4 unit squares + the 2 x 2 square. A toothpick touches at most 2 unit squares,
    // so 2 are needed for the unit squares; those 2 are inner toothpicks, so the outer 2 x 2
    // square needs a third one.
    //   +---+---+
    //   |   |   |
    //   +   +   +
    //   |   |   |
    //   +---+   +
    utils::checkTest(summary, 2, "n = 2",
                     "removed = 3, toothpicks = [H(1,0), H(1,1), H(2,1)]",
                     formatToothpicks(breakAllSquares(2)));

    // Test 3: 9 + 4 + 1 = 14 squares are broken with 6 toothpicks.
    //   +---+---+---+
    //   |   |   |   |
    //   +   +   +   +
    //   |   |   |   |
    //   +---+   +---+
    //   |   |   |   |
    //   +   +---+   +
    utils::checkTest(summary, 3, "n = 3",
                     "removed = 6, toothpicks = [H(1,0), H(1,1), H(1,2), H(2,1), H(3,0), H(3,2)]",
                     formatToothpicks(breakAllSquares(3)));

    // Test 4: the 4 x 4 board of the statement: 30 squares, broken with 9 toothpicks.
    //   +---+---+---+---+
    //   |   |       |   |
    //   +   +---+---+   +
    //   |   |   |   |   |
    //   +---+   +   +---+
    //   |   |   |   |   |
    //   +   +---+   +   +
    //   |   |   |   |   |
    //   +---+   +---+---+
    utils::checkTest(summary, 4, "n = 4 (board from the statement)",
                     "removed = 9, toothpicks = [V(0,2), H(1,0), H(1,3), H(2,1), H(2,2), "
                     "H(3,0), H(3,2), H(3,3), H(4,1)]",
                     formatToothpicks(breakAllSquares(4)));

    // Test 5: 4 x 4 checked by the exhaustive search: no 8 toothpicks break all 30 squares.
    utils::checkTest(summary, 5, "n = 4 (verified, exhaustive minimum check)",
                     "all squares broken = true, removed = 9, smaller set exists = false",
                     verify(4, true));

    // Test 6: 5 x 5, 55 squares. The exhaustive search finds no set of 13 toothpicks.
    utils::checkTest(summary, 6, "n = 5 (verified, exhaustive minimum check)",
                     "all squares broken = true, removed = 14, smaller set exists = false",
                     verify(5, true));

    // Test 7: 6 x 6, 91 squares. The exhaustive search finds no set of 18 toothpicks.
    utils::checkTest(summary, 7, "n = 6 (verified, exhaustive minimum check)",
                     "all squares broken = true, removed = 19, smaller set exists = false",
                     verify(6, true));

    // Test 8: invalid size: no board, nothing to remove.
    utils::checkTest(summary, 8, "n = 0 (invalid)",
                     "removed = 0, toothpicks = []",
                     formatToothpicks(breakAllSquares(0)));

    utils::printTestSummary(summary);
}
