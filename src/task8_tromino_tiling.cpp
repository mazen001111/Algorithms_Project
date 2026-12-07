#include "task8_tromino_tiling.h"

#include <iostream>

#include "utils/console_utils.h"

// ===== The algorithm (Kevin Osama Ayed) =====
//
// Divide and Conquer:
//   tile(sub-board of side s, with exactly one square already covered):
//     s == 2 -> base case: the three free squares form one right tromino.
//     s  > 2 -> divide the sub-board into four (s/2 x s/2) quadrants. Exactly one quadrant holds
//               the covered square. Place one tromino on the three centre squares that belong to
//               the other three quadrants. Now every quadrant has exactly one covered square, so
//               each one is the same problem at half the size: conquer the four of them.
//
// Coloring (decided inside the same recursion, three colors 0, 1, 2):
//   - Base-case trominoes. The recursion always ends on the 2 x 2 blocks of a fixed grid
//     (block (r/2, c/2)), one tromino per block. They get color (blockRow + blockCol) % 2, i.e.
//     0 / 1 like the squares of a chessboard. Two base trominoes can only share an edge if their
//     blocks are side by side, and side-by-side blocks have different parity -> different colors.
//   - Centre trominoes (placed by the divide step) get color 2. Each one sits on the corner
//     squares of three 2 x 2 blocks around a centre point; every other square next to it belongs
//     to a base tromino, so a centre tromino never shares an edge with another centre tromino.
//   So no two trominoes sharing an edge have the same color.
//
// Complexity: T(s) = 4 T(s/2) + O(1) -> O(s^2) = O(4^n) time; (4^n - 1) / 3 tiles are output.
// Space: O(4^n) for the output, plus O(n) recursion depth.

namespace {

const int CENTRE_COLOR = 2;

Tromino makeTromino(TrominoCell a, TrominoCell b, TrominoCell c, int color) {
    Tromino tile;
    tile.cells[0] = a;
    tile.cells[1] = b;
    tile.cells[2] = c;
    tile.color = color;
    return tile;
}

// Tiles the s x s sub-board with top-left corner (top, left). (holeRow, holeCol) is the one
// square inside it that is already covered (the missing square or part of a bigger tromino).
void tileBoard(int top, int left, int s, int holeRow, int holeCol, vector<Tromino>& tiles) {
    if (s == 2) {  // base case: the three free squares of a 2 x 2 block
        TrominoCell free[3];
        int count = 0;
        for (int r = top; r < top + 2; r++)
            for (int c = left; c < left + 2; c++)
                if (r != holeRow || c != holeCol) free[count++] = TrominoCell{r, c};
        int color = (top / 2 + left / 2) % 2;  // chessboard color of this 2 x 2 block
        tiles.push_back(makeTromino(free[0], free[1], free[2], color));
        return;
    }

    int half = s / 2;
    int midRow = top + half;   // first row of the bottom quadrants
    int midCol = left + half;  // first column of the right quadrants

    // The square of each quadrant that touches the centre of this sub-board.
    TrominoCell centre[4] = {
        {midRow - 1, midCol - 1},  // 0: top-left
        {midRow - 1, midCol},      // 1: top-right
        {midRow, midCol - 1},      // 2: bottom-left
        {midRow, midCol}           // 3: bottom-right
    };
    int holeQuadrant = (holeRow >= midRow ? 2 : 0) + (holeCol >= midCol ? 1 : 0);

    // Divide: one tromino on the centre squares of the three quadrants without the hole.
    TrominoCell placed[3];
    int count = 0;
    for (int q = 0; q < 4; q++)
        if (q != holeQuadrant) placed[count++] = centre[q];
    tiles.push_back(makeTromino(placed[0], placed[1], placed[2], CENTRE_COLOR));

    // Conquer: every quadrant now has exactly one covered square.
    for (int q = 0; q < 4; q++) {
        int qTop = (q >= 2) ? midRow : top;
        int qLeft = (q % 2 == 1) ? midCol : left;
        int hr = (q == holeQuadrant) ? holeRow : centre[q].row;
        int hc = (q == holeQuadrant) ? holeCol : centre[q].col;
        tileBoard(qTop, qLeft, half, hr, hc, tiles);
    }
}

}  // namespace

vector<Tromino> tileTromino(int n, int missingRow, int missingCol) {
    vector<Tromino> tiles;
    // Invalid input (n must be > 1, the missing square must be on the board): no tiles.
    if (n < 2 || n > 14) return tiles;
    int size = 1 << n;
    if (missingRow < 0 || missingCol < 0 || missingRow >= size || missingCol >= size) return tiles;

    tiles.reserve((static_cast<size_t>(size) * size - 1) / 3);
    tileBoard(0, 0, size, missingRow, missingCol, tiles);
    return tiles;
}

// ===== Result -> text =====
string formatTiles(const vector<Tromino>& tiles) {
    string text = "tiles = " + to_string(tiles.size()) + " [";
    for (size_t i = 0; i < tiles.size(); i++) {
        const Tromino& tile = tiles[i];
        if (i > 0) text += ", ";
        text += "{";
        for (int c = 0; c < 3; c++) {
            text += "(" + to_string(tile.cells[c].row) + "," + to_string(tile.cells[c].col) + ") ";
        }
        text += "color " + to_string(tile.color) + "}";
    }
    return text + "]";
}

// ===== Board drawing (for the console) =====
// One character per square: '#' = missing square, '0' / '1' / '2' = color of the tromino there.
static string drawBoard(int n, int missingRow, int missingCol, const vector<Tromino>& tiles) {
    int size = 1 << n;
    vector<string> grid(size, string(size, '.'));
    if (missingRow >= 0 && missingRow < size && missingCol >= 0 && missingCol < size)
        grid[missingRow][missingCol] = '#';
    for (const Tromino& tile : tiles)
        for (int k = 0; k < 3; k++)
            grid[tile.cells[k].row][tile.cells[k].col] = static_cast<char>('0' + tile.color);

    string text;
    for (int r = 0; r < size; r++) {
        for (int c = 0; c < size; c++) {
            if (c > 0) text += ' ';
            text += grid[r][c];
        }
        text += '\n';
    }
    return text;
}

// ===== Custom input =====
void runTask8CustomInput() {
    utils::printBanner("TROMINO TILING - CUSTOM INPUT");

    // 6 (a 64 x 64 board) is only a practical limit for the console.
    int n = utils::readIntInRange("Enter n (board is 2^n x 2^n, 2..6): ", 2, 6);
    int size = 1 << n;

    string prompt = "Missing square as \"row col\" (0.." + to_string(size - 1) + "): ";
    vector<int> missing = utils::readIntsOnLine(prompt, 2, 0, size - 1);

    vector<Tromino> tiles = tileTromino(n, missing[0], missing[1]);
    cout << "\nBoard: " << size << " x " << size << '\n'
         << "Result: " << formatTiles(tiles) << "\n\n"
         << "Board ('#' = missing square, digit = tromino color):\n"
         << drawBoard(n, missing[0], missing[1], tiles);
}

// ===== Task menu =====
void runTask8() {
    utils::runTaskMenu("COLORED TROMINO TILING", runTask8CustomInput, runTask8Tests);
}
