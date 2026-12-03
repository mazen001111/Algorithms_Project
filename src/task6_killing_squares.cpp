#include "task6_killing_squares.h"

#include <iostream>

#include "utils/console_utils.h"

// ----- Core algorithm --------------------------------------------------------

KillingSquaresResult breakAllSquares(int n) {
    // TODO(Student 6): Implement the Dynamic Programming algorithm.
    //   - Use only `n`; never read from std::cin or print here.
    //   - Fill result.removedToothpicks with a minimum-size set of toothpicks whose
    //     removal breaks the boundary of every square of every size.
    (void)n;  // Remove this line once `n` is used.

    KillingSquaresResult result;
    return result;
}

// ----- Output formatting -----------------------------------------------------

std::string formatKillingSquaresResult(const KillingSquaresResult& result) {
    std::string text = "removed = " + std::to_string(result.removedToothpicks.size()) +
                       ", toothpicks = [";
    for (std::size_t i = 0; i < result.removedToothpicks.size(); ++i) {
        const Toothpick& toothpick = result.removedToothpicks[i];
        if (i > 0) {
            text += ", ";
        }
        text += (toothpick.orientation == ToothpickOrientation::Horizontal ? "H" : "V");
        text += "(" + std::to_string(toothpick.row) + "," + std::to_string(toothpick.col) + ")";
    }
    return text + "]";
}

// ----- Custom input ----------------------------------------------------------

void runTask6CustomInput() {
    utils::printBanner("KILLING SQUARES - CUSTOM INPUT");

    const int n = utils::readIntInRange(
        "Enter the board size n (" + std::to_string(kMinKillingSquaresN) + ".." +
            std::to_string(kMaxKillingSquaresN) + "): ",
        kMinKillingSquaresN, kMaxKillingSquaresN);

    const KillingSquaresResult result = breakAllSquares(n);
    std::cout << "\nResult: " << formatKillingSquaresResult(result) << '\n'
              << "(H = horizontal, V = vertical; see include/task6_killing_squares.h)\n";
}

// ----- Task submenu ----------------------------------------------------------

void runTask6() {
    utils::runTaskMenu("KILLING SQUARES", runTask6CustomInput, runTask6Tests);
}
