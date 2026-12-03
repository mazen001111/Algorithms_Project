#include "task8_tromino_tiling.h"

#include <iostream>

#include "utils/console_utils.h"

// ===== The algorithm (Student 8) =====
std::vector<Tromino> tileTromino(int n, int missingRow, int missingCol) {
    std::vector<Tromino> tiles;
    // TODO(Student 8): Divide and Conquer algorithm. Use the parameters, fill `tiles`. No cin/cout here.
    return tiles;
}

// ===== Result -> text =====
std::string formatTiles(const std::vector<Tromino>& tiles) {
    std::string text = "tiles = " + std::to_string(tiles.size()) + " [";
    for (size_t i = 0; i < tiles.size(); i++) {
        const Tromino& tile = tiles[i];
        if (i > 0) text += ", ";
        text += "{";
        for (int c = 0; c < 3; c++) {
            text += "(" + std::to_string(tile.cells[c].row) + "," + std::to_string(tile.cells[c].col) + ") ";
        }
        text += "color " + std::to_string(tile.color) + "}";
    }
    return text + "]";
}

// ===== Custom input =====
void runTask8CustomInput() {
    utils::printBanner("TROMINO TILING - CUSTOM INPUT");

    // 6 (a 64 x 64 board) is only a practical limit for the console.
    int n = utils::readIntInRange("Enter n (board is 2^n x 2^n, 2..6): ", 2, 6);
    int size = 1 << n;

    std::string prompt = "Missing square as \"row col\" (0.." + std::to_string(size - 1) + "): ";
    std::vector<int> missing = utils::readIntsOnLine(prompt, 2, 0, size - 1);

    std::vector<Tromino> tiles = tileTromino(n, missing[0], missing[1]);
    std::cout << "\nBoard: " << size << " x " << size << '\n'
              << "Result: " << formatTiles(tiles) << '\n';
}

// ===== Task menu =====
void runTask8() {
    utils::runTaskMenu("COLORED TROMINO TILING", runTask8CustomInput, runTask8Tests);
}
