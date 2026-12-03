#include "task2_domino_tiling.h"

#include <iostream>

#include "utils/console_utils.h"

// ===== The algorithm (Student 2) =====
DominoTilingResult tileDominoes(int n, BoardCell missing1, BoardCell missing2) {
    DominoTilingResult result;
    // TODO(Student 2): Brute Force algorithm. Use the parameters, fill `result`. No cin/cout here.
    return result;
}

// ===== Result -> text =====
static std::string cellText(const BoardCell& cell) {
    return "(" + std::to_string(cell.row) + "," + std::to_string(cell.col) + ")";
}

std::string formatDominoTilingResult(const DominoTilingResult& result) {
    std::string text = std::string("possible = ") + (result.possible ? "true" : "false") + ", dominoes = [";
    for (size_t i = 0; i < result.dominoes.size(); i++) {
        if (i > 0) text += ", ";
        text += cellText(result.dominoes[i].first) + "-" + cellText(result.dominoes[i].second);
    }
    return text + "]";
}

// ===== Custom input =====
void runTask2CustomInput() {
    utils::printBanner("DOMINO TILING - CUSTOM INPUT");

    int n = utils::readIntInRange("Enter board size n (2..8): ", 2, 8);
    std::string range = "(0.." + std::to_string(n - 1) + "): ";

    while (true) {
        std::vector<int> a = utils::readIntsOnLine("Missing square 1 as \"row col\" " + range, 2, 0, n - 1);
        std::vector<int> b = utils::readIntsOnLine("Missing square 2 as \"row col\" " + range, 2, 0, n - 1);

        if (a == b) {
            std::cout << "The two missing squares must be different.\n";
        } else if ((a[0] + a[1]) % 2 == (b[0] + b[1]) % 2) {
            std::cout << "The two missing squares must have opposite colors.\n";
        } else {
            DominoTilingResult result = tileDominoes(n, {a[0], a[1]}, {b[0], b[1]});
            std::cout << "\nResult: " << formatDominoTilingResult(result) << '\n';
            return;
        }
    }
}

// ===== Task menu =====
void runTask2() {
    utils::runTaskMenu("DOMINO TILING", runTask2CustomInput, runTask2Tests);
}
