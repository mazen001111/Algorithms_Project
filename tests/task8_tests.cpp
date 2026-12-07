// Tests for Task 8 - Colored Tromino Tiling (Kevin Osama Ayed)
// Rows and columns are zero-based. Colors are 0, 1 and 2.
// Tests 1-3 were traced by hand (the board is drawn under each test: '#' = missing square,
// the digit = the color of the tromino on that square). The larger boards are checked by
// verifyTiling(), which tests every rule of the problem.

#include "task8_tromino_tiling.h"
#include "utils/test_utils.h"

#include <vector>

namespace {

// Checks one result against every rule: (4^n - 1) / 3 tiles, each tile is a right tromino
// (three squares of one 2 x 2 block) inside the board, tiles don't overlap, every square except
// the missing one is covered, colors are 0..2, and trominoes sharing an edge have different colors.
bool isValidTiling(int n, int missingRow, int missingCol, const vector<Tromino>& tiles) {
    int size = 1 << n;
    if (static_cast<int>(tiles.size()) != (size * size - 1) / 3) return false;

    vector<vector<int>> owner(size, vector<int>(size, -1));
    for (int i = 0; i < static_cast<int>(tiles.size()); i++) {
        const Tromino& t = tiles[i];
        if (t.color < 0 || t.color > 2) return false;
        int minRow = t.cells[0].row, maxRow = minRow, minCol = t.cells[0].col, maxCol = minCol;
        for (int k = 0; k < 3; k++) {
            int r = t.cells[k].row, c = t.cells[k].col;
            if (r < 0 || c < 0 || r >= size || c >= size) return false;
            if (r == missingRow && c == missingCol) return false;
            if (owner[r][c] != -1) return false;
            owner[r][c] = i;
            minRow = min(minRow, r); maxRow = max(maxRow, r);
            minCol = min(minCol, c); maxCol = max(maxCol, c);
        }
        if (maxRow - minRow != 1 || maxCol - minCol != 1) return false;  // not an L shape
    }
    for (int r = 0; r < size; r++) {
        for (int c = 0; c < size; c++) {
            int me = owner[r][c];
            if (me < 0) {
                if (r != missingRow || c != missingCol) return false;  // uncovered square
                continue;
            }
            if (r + 1 < size && owner[r + 1][c] >= 0 && owner[r + 1][c] != me &&
                tiles[owner[r + 1][c]].color == tiles[me].color) return false;
            if (c + 1 < size && owner[r][c + 1] >= 0 && owner[r][c + 1] != me &&
                tiles[owner[r][c + 1]].color == tiles[me].color) return false;
        }
    }
    return true;
}

string verifyTiling(int n, int missingRow, int missingCol) {
    vector<Tromino> tiles = tileTromino(n, missingRow, missingCol);
    return string("valid = ") + (isValidTiling(n, missingRow, missingCol, tiles) ? "true" : "false") +
           ", tiles = " + to_string(tiles.size());
}

// Runs every missing square of a 2^n x 2^n board and counts the valid tilings.
string verifyEveryMissingSquare(int n) {
    int size = 1 << n;
    int valid = 0;
    for (int r = 0; r < size; r++)
        for (int c = 0; c < size; c++)
            if (isValidTiling(n, r, c, tileTromino(n, r, c))) valid++;
    return "valid boards = " + to_string(valid) + " / " + to_string(size * size);
}

}  // namespace

void runTask8Tests() {
    utils::printTestHeader("TROMINO TILING TESTS");
    utils::TestSummary summary;

    // Test 1: missing corner. Centre tromino (color 2) covers the centre squares of the other
    // three quadrants; each quadrant is then one 2 x 2 base case (colors 0/1 like a chessboard).
    //   # 0 1 1
    //   0 0 2 1
    //   1 2 2 0
    //   1 1 0 0
    utils::checkTest(summary, 1, "n = 2, missing (0,0)",
                     "tiles = 5 [{(1,2) (2,1) (2,2) color 2}, {(0,1) (1,0) (1,1) color 0}, "
                     "{(0,2) (0,3) (1,3) color 1}, {(2,0) (3,0) (3,1) color 1}, "
                     "{(2,3) (3,2) (3,3) color 0}]",
                     formatTiles(tileTromino(2, 0, 0)));

    // Test 2: missing square next to the centre (top-right quadrant).
    //   0 0 1 1
    //   0 2 # 1
    //   1 2 2 0
    //   1 1 0 0
    utils::checkTest(summary, 2, "n = 2, missing (1,2)",
                     "tiles = 5 [{(1,1) (2,1) (2,2) color 2}, {(0,0) (0,1) (1,0) color 0}, "
                     "{(0,2) (0,3) (1,3) color 1}, {(2,0) (3,0) (3,1) color 1}, "
                     "{(2,3) (3,2) (3,3) color 0}]",
                     formatTiles(tileTromino(2, 1, 2)));

    // Test 3: 8 x 8, two levels of recursion. The first centre tromino goes on (3,3) (3,4) (4,3)
    // because (5,6) is in the bottom-right quadrant.
    //   0 0 1 1 0 0 1 1
    //   0 2 2 1 0 2 2 1
    //   1 2 0 0 1 1 2 0
    //   1 1 0 2 2 1 0 0
    //   0 0 1 2 0 0 1 1
    //   0 2 1 1 0 2 # 1
    //   1 2 2 0 1 2 2 0
    //   1 1 0 0 1 1 0 0
    utils::checkTest(summary, 3, "n = 3, missing (5,6)",
                     "tiles = 21 [{(3,3) (3,4) (4,3) color 2}, {(1,1) (1,2) (2,1) color 2}, "
                     "{(0,0) (0,1) (1,0) color 0}, {(0,2) (0,3) (1,3) color 1}, "
                     "{(2,0) (3,0) (3,1) color 1}, {(2,2) (2,3) (3,2) color 0}, "
                     "{(1,5) (1,6) (2,6) color 2}, {(0,4) (0,5) (1,4) color 0}, "
                     "{(0,6) (0,7) (1,7) color 1}, {(2,4) (2,5) (3,5) color 1}, "
                     "{(2,7) (3,6) (3,7) color 0}, {(5,1) (6,1) (6,2) color 2}, "
                     "{(4,0) (4,1) (5,0) color 0}, {(4,2) (5,2) (5,3) color 1}, "
                     "{(6,0) (7,0) (7,1) color 1}, {(6,3) (7,2) (7,3) color 0}, "
                     "{(5,5) (6,5) (6,6) color 2}, {(4,4) (4,5) (5,4) color 0}, "
                     "{(4,6) (4,7) (5,7) color 1}, {(6,4) (7,4) (7,5) color 1}, "
                     "{(6,7) (7,6) (7,7) color 0}]",
                     formatTiles(tileTromino(3, 5, 6)));

    // Test 4: 16 x 16, missing square in the middle of the board. (256 - 1) / 3 = 85 tiles.
    utils::checkTest(summary, 4, "n = 4, missing (7,8) (verified)",
                     "valid = true, tiles = 85",
                     verifyTiling(4, 7, 8));

    // Test 5: 64 x 64, missing the last corner. (4096 - 1) / 3 = 1365 tiles.
    utils::checkTest(summary, 5, "n = 6, missing (63,63) (verified)",
                     "valid = true, tiles = 1365",
                     verifyTiling(6, 63, 63));

    // Test 6: 32 x 32, every one of the 1024 possible missing squares.
    utils::checkTest(summary, 6, "n = 5, every missing square (verified)",
                     "valid boards = 1024 / 1024",
                     verifyEveryMissingSquare(5));

    // Test 7: invalid input, n must be greater than 1 -> no tiles.
    utils::checkTest(summary, 7, "n = 1, missing (0,0) (invalid)",
                     "tiles = 0 []",
                     formatTiles(tileTromino(1, 0, 0)));

    // Test 8: invalid input, the missing square is outside the 4 x 4 board -> no tiles.
    utils::checkTest(summary, 8, "n = 2, missing (4,0) (invalid)",
                     "tiles = 0 []",
                     formatTiles(tileTromino(2, 4, 0)));

    utils::printTestSummary(summary);
}
