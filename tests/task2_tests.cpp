// Tests for Task 2 - Domino Tiling (Mohamed Ahmed Amin)
// Rows and columns are zero-based.
// Tests 1-4 were traced by hand (the board is drawn under each test: '#' = missing square,
// the same letter = the two squares of one domino, in the order they were placed). The larger
// boards are checked by verifyTiling(), which tests every rule of the problem.

#include "task2_domino_tiling.h"
#include "utils/test_utils.h"

#include <vector>

namespace {

// Checks one result against every rule: (n^2 - 2) / 2 dominoes, each domino covers two
// horizontally or vertically adjacent squares on the board, no domino covers a missing square,
// dominoes don't overlap, and every square except the two missing ones is covered.
bool isValidTiling(int n, BoardCell missing1, BoardCell missing2, const DominoTilingResult& result) {
    if (!result.possible) return false;
    if (static_cast<int>(result.dominoes.size()) != (n * n - 2) / 2) return false;

    vector<vector<bool>> covered(n, vector<bool>(n, false));
    covered[missing1.row][missing1.col] = true;
    covered[missing2.row][missing2.col] = true;

    for (const Domino& d : result.dominoes) {
        int rowGap = d.first.row - d.second.row;
        int colGap = d.first.col - d.second.col;
        if (rowGap * rowGap + colGap * colGap != 1) return false;  // not two adjacent squares
        for (BoardCell cell : {d.first, d.second}) {
            if (cell.row < 0 || cell.col < 0 || cell.row >= n || cell.col >= n) return false;
            if (covered[cell.row][cell.col]) return false;  // overlap or a missing square
            covered[cell.row][cell.col] = true;
        }
    }
    for (int r = 0; r < n; r++)
        for (int c = 0; c < n; c++)
            if (!covered[r][c]) return false;  // uncovered square
    return true;
}

string verifyTiling(int n, BoardCell missing1, BoardCell missing2) {
    DominoTilingResult result = tileDominoes(n, missing1, missing2);
    return string("valid = ") + (isValidTiling(n, missing1, missing2, result) ? "true" : "false") +
           ", dominoes = " + to_string(result.dominoes.size());
}

// Runs every pair of opposite-colored missing squares on an n x n board and counts the results.
// For even n every pair should give a valid tiling; for odd n every pair should be impossible.
string verifyEveryPair(int n) {
    int pairs = 0, valid = 0, impossible = 0;
    for (int a = 0; a < n * n; a++) {
        for (int b = a + 1; b < n * n; b++) {
            BoardCell m1{a / n, a % n}, m2{b / n, b % n};
            if ((m1.row + m1.col) % 2 == (m2.row + m2.col) % 2) continue;  // same color
            pairs++;
            DominoTilingResult result = tileDominoes(n, m1, m2);
            if (isValidTiling(n, m1, m2, result)) valid++;
            else if (!result.possible && result.dominoes.empty()) impossible++;
        }
    }
    return "pairs = " + to_string(pairs) + ", valid = " + to_string(valid) +
           ", impossible = " + to_string(impossible);
}

}  // namespace

void runTask2Tests() {
    utils::printTestHeader("DOMINO TILING TESTS");
    utils::TestSummary summary;

    // Test 1: board from the project statement. The search never has to backtrack.
    //   # a a b
    //   c c d b
    //   e e d f
    //   g g # f
    utils::checkTest(summary, 1, "n = 4, missing (0,0) and (3,2)",
                     "possible = true, dominoes = [(0,1)-(0,2), (0,3)-(1,3), (1,0)-(1,1), "
                     "(1,2)-(2,2), (2,0)-(2,1), (2,3)-(3,3), (3,0)-(3,1)]",
                     formatDominoTilingResult(tileDominoes(4, {0, 0}, {3, 2})));

    // Test 2: smallest board. Only (1,0) and (1,1) are left, one horizontal domino.
    //   # #
    //   a a
    utils::checkTest(summary, 2, "n = 2, missing (0,0) and (0,1)",
                     "possible = true, dominoes = [(1,0)-(1,1)]",
                     formatDominoTilingResult(tileDominoes(2, {0, 0}, {0, 1})));

    // Test 3: needs backtracking. At (2,0) the search first tries (2,0)-(2,1); then (2,2) must
    // go down to (3,2), and (3,0) has no free neighbor -> dead end. It undoes both dominoes and
    // tries (2,0)-(3,0) instead, which works.
    //   a # b b
    //   a c c d
    //   e f f d
    //   e # g g
    utils::checkTest(summary, 3, "n = 4, missing (0,1) and (3,1)",
                     "possible = true, dominoes = [(0,0)-(1,0), (0,2)-(0,3), (1,1)-(1,2), "
                     "(1,3)-(2,3), (2,0)-(3,0), (2,1)-(2,2), (3,2)-(3,3)]",
                     formatDominoTilingResult(tileDominoes(4, {0, 1}, {3, 1})));

    // Test 4: odd board. 3 x 3 - 2 = 7 squares, an odd number, so no tiling exists.
    utils::checkTest(summary, 4, "n = 3, missing (0,0) and (0,1)",
                     "possible = false, dominoes = []",
                     formatDominoTilingResult(tileDominoes(3, {0, 0}, {0, 1})));

    // Test 5: full-size chessboard, missing two squares of the first column. 62 / 2 = 31 dominoes.
    utils::checkTest(summary, 5, "n = 8, missing (0,0) and (7,0) (verified)",
                     "valid = true, dominoes = 31",
                     verifyTiling(8, {0, 0}, {7, 0}));

    // Test 6: 6 x 6, missing squares far apart. 34 / 2 = 17 dominoes.
    utils::checkTest(summary, 6, "n = 6, missing (0,1) and (5,5) (verified)",
                     "valid = true, dominoes = 17",
                     verifyTiling(6, {0, 1}, {5, 5}));

    // Test 7: 8 x 8, every one of the 32 x 32 opposite-colored pairs.
    utils::checkTest(summary, 7, "n = 8, every opposite-colored pair (verified)",
                     "pairs = 1024, valid = 1024, impossible = 0",
                     verifyEveryPair(8));

    // Test 8: 7 x 7, every opposite-colored pair. 47 squares is odd, so all are impossible.
    utils::checkTest(summary, 8, "n = 7, every opposite-colored pair (verified)",
                     "pairs = 600, valid = 0, impossible = 600",
                     verifyEveryPair(7));

    // Test 9: invalid input, both missing squares have the same color -> no tiling.
    utils::checkTest(summary, 9, "n = 4, missing (0,0) and (1,1) (same color)",
                     "possible = false, dominoes = []",
                     formatDominoTilingResult(tileDominoes(4, {0, 0}, {1, 1})));

    // Test 10: invalid input, a missing square outside the 4 x 4 board -> no tiling.
    utils::checkTest(summary, 10, "n = 4, missing (0,0) and (4,1) (invalid)",
                     "possible = false, dominoes = []",
                     formatDominoTilingResult(tileDominoes(4, {0, 0}, {4, 1})));

    utils::printTestSummary(summary);
}
