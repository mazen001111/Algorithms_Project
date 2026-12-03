#include "task2_domino_tiling.h"

#include <iostream>

#include "utils/console_utils.h"

// ----- Core algorithm --------------------------------------------------------

DominoTilingResult tileDominoes(int n, BoardCell missing1, BoardCell missing2) {
    // TODO(Student 2): Implement the Brute Force algorithm.
    //   - Use only the parameters; never read from std::cin or print here.
    //   - Set result.possible; when possible, fill result.dominoes with one valid tiling.
    (void)n;  // Remove these lines once the parameters are used.
    (void)missing1;
    (void)missing2;

    DominoTilingResult result;
    return result;
}

// ----- Output formatting -----------------------------------------------------

namespace {

std::string formatCell(const BoardCell& cell) {
    return "(" + std::to_string(cell.row) + "," + std::to_string(cell.col) + ")";
}

}  // namespace

std::string formatDominoTilingResult(const DominoTilingResult& result) {
    std::string text = std::string("possible = ") + (result.possible ? "true" : "false") +
                       ", dominoes = [";
    for (std::size_t i = 0; i < result.dominoes.size(); ++i) {
        if (i > 0) {
            text += ", ";
        }
        text += formatCell(result.dominoes[i].first) + "-" + formatCell(result.dominoes[i].second);
    }
    return text + "]";
}

// ----- Custom input ----------------------------------------------------------

namespace {

BoardCell readCell(const std::string& label, int n) {
    const std::vector<int> values =
        utils::readIntsOnLine("Enter " + label + " as \"row col\" (0.." + std::to_string(n - 1) + "): ",
                              2, 0, n - 1);
    return BoardCell{values[0], values[1]};
}

}  // namespace

void runTask2CustomInput() {
    utils::printBanner("DOMINO TILING - CUSTOM INPUT");

    const int n = utils::readIntInRange(
        "Enter board size n (" + std::to_string(kDominoMinBoardSize) + ".." +
            std::to_string(kDominoMaxBoardSize) + "): ",
        kDominoMinBoardSize, kDominoMaxBoardSize);

    BoardCell missing1;
    BoardCell missing2;
    while (true) {
        missing1 = readCell("missing square 1", n);
        missing2 = readCell("missing square 2", n);

        if (missing1 == missing2) {
            std::cout << "The two missing squares must be different.\n";
        } else if ((missing1.row + missing1.col) % 2 == (missing2.row + missing2.col) % 2) {
            std::cout << "The two missing squares must have opposite colors.\n";
        } else {
            break;
        }
    }

    const DominoTilingResult result = tileDominoes(n, missing1, missing2);
    std::cout << "\nResult: " << formatDominoTilingResult(result) << '\n';
}

// ----- Task submenu ----------------------------------------------------------

void runTask2() {
    utils::runTaskMenu("DOMINO TILING", runTask2CustomInput, runTask2Tests);
}
