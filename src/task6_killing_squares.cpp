#include "task6_killing_squares.h"

#include <iostream>

#include "utils/console_utils.h"

// ===== The algorithm (Student 6) =====
KillingSquaresResult breakAllSquares(int n) {
    KillingSquaresResult result;
    // TODO(Student 6): Dynamic Programming algorithm. Use `n`, fill `result`. No cin/cout here.
    return result;
}

// ===== Result -> text =====
std::string formatKillingSquaresResult(const KillingSquaresResult& result) {
    std::string text = "removed = " + std::to_string(result.removedToothpicks.size()) + ", toothpicks = [";
    for (size_t i = 0; i < result.removedToothpicks.size(); i++) {
        const Toothpick& t = result.removedToothpicks[i];
        if (i > 0) text += ", ";
        text += (t.horizontal ? "H(" : "V(") + std::to_string(t.row) + "," + std::to_string(t.col) + ")";
    }
    return text + "]";
}

// ===== Custom input =====
void runTask6CustomInput() {
    utils::printBanner("KILLING SQUARES - CUSTOM INPUT");

    // 10 is only a practical limit for the console.
    int n = utils::readIntInRange("Enter the board size n (1..10): ", 1, 10);

    KillingSquaresResult result = breakAllSquares(n);
    std::cout << "\nResult: " << formatKillingSquaresResult(result) << '\n'
              << "(H = horizontal, V = vertical)\n";
}

// ===== Task menu =====
void runTask6() {
    utils::runTaskMenu("KILLING SQUARES", runTask6CustomInput, runTask6Tests);
}
