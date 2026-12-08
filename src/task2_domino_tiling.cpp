#include "task2_domino_tiling.h"

#include <iostream>

#include "utils/console_utils.h"

// ===== The algorithm (Mohamed Ahmed Amin) =====
//
// Brute Force (exhaustive search with backtracking):
//   Mark the two missing squares as covered. Then repeat:
//     - find the first free square in row-major order (top to bottom, left to right);
//     - every square before it is already covered, so the domino that covers it can only go
//       to the right (horizontal) or down (vertical). Try both choices, one after the other;
//     - after a choice, solve the rest of the board the same way. If that fails, remove the
//       domino and try the other choice. If neither works, report failure to the caller.
//   If no free square is left, the board is tiled. If every choice fails, no tiling exists.
//   Every possible tiling corresponds to exactly one path of choices, so the search tries
//   all of them in the worst case, which is what makes it brute force.
//
// Quick checks before the search (these only reject inputs, they never build a tiling):
//   - both squares must be on the board and different;
//   - n x n - 2 must be even: every domino covers 2 squares. For odd n it is odd -> impossible;
//   - the squares must have opposite colors ((row + col) % 2 differs). Every domino covers one
//     black and one white square, so the two colors must stay equal after removing the squares.
//
// Complexity: each free square has at most 2 choices and a tiling uses (n^2 - 2) / 2 dominoes,
// so the search tree has at most 2^((n^2 - 2) / 2) leaves -> O(2^(n^2 / 2)) time in the worst
// case (finding the first free square costs O(n^2) more per step). Space: O(n^2) for the board
// and the domino list, plus O(n^2) recursion depth.

namespace {

// Covers the rest of the board starting the scan at square index `from` (row * n + col).
// covered[r][c] is true for missing squares and squares already under a domino.
bool placeDominoes(int n, vector<vector<bool>>& covered, int from, vector<Domino>& dominoes) {
    // Find the first free square. Squares before `from` are known to be covered.
    int index = from;
    while (index < n * n && covered[index / n][index % n]) index++;
    if (index == n * n) return true;  // nothing left to cover: the tiling is complete

    int r = index / n;
    int c = index % n;

    // Choice 1: horizontal domino (r, c)-(r, c + 1).
    if (c + 1 < n && !covered[r][c + 1]) {
        covered[r][c] = covered[r][c + 1] = true;
        dominoes.push_back({{r, c}, {r, c + 1}});
        if (placeDominoes(n, covered, index + 1, dominoes)) return true;
        dominoes.pop_back();  // backtrack
        covered[r][c] = covered[r][c + 1] = false;
    }

    // Choice 2: vertical domino (r, c)-(r + 1, c).
    if (r + 1 < n && !covered[r + 1][c]) {
        covered[r][c] = covered[r + 1][c] = true;
        dominoes.push_back({{r, c}, {r + 1, c}});
        if (placeDominoes(n, covered, index + 1, dominoes)) return true;
        dominoes.pop_back();  // backtrack
        covered[r][c] = covered[r + 1][c] = false;
    }

    return false;  // this square cannot be covered with the dominoes placed so far
}

bool onBoard(int n, BoardCell cell) {
    return cell.row >= 0 && cell.row < n && cell.col >= 0 && cell.col < n;
}

}  // namespace

DominoTilingResult tileDominoes(int n, BoardCell missing1, BoardCell missing2) {
    DominoTilingResult result;

    // Invalid input: board size out of range, a square off the board, or the same square twice.
    if (n < 2 || n > 8 || !onBoard(n, missing1) || !onBoard(n, missing2)) return result;
    if (missing1.row == missing2.row && missing1.col == missing2.col) return result;

    // Counting checks: an odd number of squares, or unequal colors, can never be tiled.
    if ((n * n - 2) % 2 != 0) return result;
    if ((missing1.row + missing1.col) % 2 == (missing2.row + missing2.col) % 2) return result;

    vector<vector<bool>> covered(n, vector<bool>(n, false));
    covered[missing1.row][missing1.col] = true;
    covered[missing2.row][missing2.col] = true;

    result.dominoes.reserve((n * n - 2) / 2);
    result.possible = placeDominoes(n, covered, 0, result.dominoes);
    if (!result.possible) result.dominoes.clear();
    return result;
}

// ===== Result -> text =====
static string cellText(const BoardCell& cell) {
    return "(" + to_string(cell.row) + "," + to_string(cell.col) + ")";
}

string formatDominoTilingResult(const DominoTilingResult& result) {
    string text = string("possible = ") + (result.possible ? "true" : "false") + ", dominoes = [";
    for (size_t i = 0; i < result.dominoes.size(); i++) {
        if (i > 0) text += ", ";
        text += cellText(result.dominoes[i].first) + "-" + cellText(result.dominoes[i].second);
    }
    return text + "]";
}

// ===== Board drawing (for the console) =====
// One character per square: '#' = missing square, the same letter = the two squares of one
// domino (a, b, c, ... in the order the dominoes were placed), '.' = not covered.
static string drawBoard(int n, BoardCell missing1, BoardCell missing2,
                        const DominoTilingResult& result) {
    const string labels = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    vector<string> grid(n, string(n, '.'));
    grid[missing1.row][missing1.col] = '#';
    grid[missing2.row][missing2.col] = '#';
    for (size_t i = 0; i < result.dominoes.size(); i++) {
        char label = labels[i % labels.size()];
        grid[result.dominoes[i].first.row][result.dominoes[i].first.col] = label;
        grid[result.dominoes[i].second.row][result.dominoes[i].second.col] = label;
    }

    string text;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (c > 0) text += ' ';
            text += grid[r][c];
        }
        text += '\n';
    }
    return text;
}

// ===== Custom input =====
void runTask2CustomInput() {
    utils::printBanner("DOMINO TILING - CUSTOM INPUT");

    int n = utils::readIntInRange("Enter board size n (2..8): ", 2, 8);
    string range = "(0.." + to_string(n - 1) + "): ";

    while (true) {
        vector<int> a = utils::readIntsOnLine("Missing square 1 as \"row col\" " + range, 2, 0, n - 1);
        vector<int> b = utils::readIntsOnLine("Missing square 2 as \"row col\" " + range, 2, 0, n - 1);

        if (a == b) {
            cout << "The two missing squares must be different.\n";
        } else if ((a[0] + a[1]) % 2 == (b[0] + b[1]) % 2) {
            cout << "The two missing squares must have opposite colors.\n";
        } else {
            DominoTilingResult result = tileDominoes(n, {a[0], a[1]}, {b[0], b[1]});
            cout << "\nResult: " << formatDominoTilingResult(result) << '\n';
            if (result.possible) {
                cout << "\nBoard ('#' = missing square, same letter = one domino):\n"
                     << drawBoard(n, {a[0], a[1]}, {b[0], b[1]}, result);
            }
            return;
        }
    }
}

// ===== Task menu =====
void runTask2() {
    utils::runTaskMenu("DOMINO TILING", runTask2CustomInput, runTask2Tests);
}
