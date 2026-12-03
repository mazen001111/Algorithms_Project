#include "task8_tromino_tiling.h"

#include <iostream>

#include "utils/console_utils.h"

// ----- Core algorithm --------------------------------------------------------

TrominoTilingResult tileTromino(int n, int missingRow, int missingCol) {
    // TODO(Student 8): Implement the Divide and Conquer algorithm.
    //   - Use only the parameters; never read from std::cin or print here.
    //   - Fill result.tiles with trominoes covering every square except the missing
    //     one, each colored 0..2 so that edge-sharing trominoes differ in color.
    (void)n;  // Remove these lines once the parameters are used.
    (void)missingRow;
    (void)missingCol;

    TrominoTilingResult result;
    return result;
}

// ----- Output formatting -----------------------------------------------------

std::string formatTrominoTilingResult(const TrominoTilingResult& result) {
    std::string text = "tiles = " + std::to_string(result.tiles.size()) + " [";
    for (std::size_t i = 0; i < result.tiles.size(); ++i) {
        const Tromino& tile = result.tiles[i];
        if (i > 0) {
            text += ", ";
        }
        text += "{";
        for (std::size_t c = 0; c < tile.cells.size(); ++c) {
            if (c > 0) {
                text += " ";
            }
            text += "(" + std::to_string(tile.cells[c].row) + "," + std::to_string(tile.cells[c].col) + ")";
        }
        text += " color " + std::to_string(tile.color) + "}";
    }
    return text + "]";
}

// ----- Custom input ----------------------------------------------------------

void runTask8CustomInput() {
    utils::printBanner("TROMINO TILING - CUSTOM INPUT");

    const int n = utils::readIntInRange(
        "Enter n (board is 2^n x 2^n, " + std::to_string(kMinTrominoN) + ".." +
            std::to_string(kMaxTrominoN) + "): ",
        kMinTrominoN, kMaxTrominoN);

    const int size = 1 << n;
    const std::vector<int> missing = utils::readIntsOnLine(
        "Enter the missing square as \"row col\" (0.." + std::to_string(size - 1) + "): ",
        2, 0, size - 1);

    const TrominoTilingResult result = tileTromino(n, missing[0], missing[1]);
    std::cout << "\nBoard: " << size << " x " << size << '\n'
              << "Result: " << formatTrominoTilingResult(result) << '\n';
}

// ----- Task submenu ----------------------------------------------------------

void runTask8() {
    utils::runTaskMenu("COLORED TROMINO TILING", runTask8CustomInput, runTask8Tests);
}
