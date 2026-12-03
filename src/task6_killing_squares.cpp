#include "task6_killing_squares.h"

#include <iostream>

#include "utils/console_utils.h"

// ===== The algorithm (Student 6) =====
std::vector<Toothpick> breakAllSquares(int n) {
    std::vector<Toothpick> removedToothpicks;
    // TODO(Student 6): Dynamic Programming algorithm. Use `n`, fill `removedToothpicks`. No cin/cout here.
    return removedToothpicks;
}

// ===== Result -> text =====
std::string formatToothpicks(const std::vector<Toothpick>& removedToothpicks) {
    std::string text = "removed = " + std::to_string(removedToothpicks.size()) + ", toothpicks = [";
    for (size_t i = 0; i < removedToothpicks.size(); i++) {
        const Toothpick& t = removedToothpicks[i];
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

    std::vector<Toothpick> removedToothpicks = breakAllSquares(n);
    std::cout << "\nResult: " << formatToothpicks(removedToothpicks) << '\n'
              << "(H = horizontal, V = vertical)\n";
}

// ===== Task menu =====
void runTask6() {
    utils::runTaskMenu("KILLING SQUARES", runTask6CustomInput, runTask6Tests);
}
