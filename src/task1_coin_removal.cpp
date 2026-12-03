#include "task1_coin_removal.h"

#include <cctype>
#include <iostream>

#include "utils/console_utils.h"

// ----- Core algorithm --------------------------------------------------------

CoinRemovalResult removeCoins(const std::vector<char>& coins) {
    // TODO(Student 1): Implement the Greedy algorithm.
    //   - Use only the `coins` parameter; never read from std::cin or print here.
    //   - Set result.possible, and when possible, fill result.flips with the
    //     zero-based original positions of the removed coins, in removal order.
    (void)coins;  // Remove this line once `coins` is used.

    CoinRemovalResult result;
    return result;
}

// ----- Output formatting -----------------------------------------------------

std::string formatCoinRemovalResult(const CoinRemovalResult& result) {
    return std::string("possible = ") + (result.possible ? "true" : "false") +
           ", flips = [" + utils::joinInts(result.flips) + "]";
}

// ----- Custom input ----------------------------------------------------------

namespace {

// Reads a row such as "THHTHH" (spaces ignored, case-insensitive).
std::vector<char> readCoinRow() {
    while (true) {
        const std::string line = utils::readLine("Enter the coins as H/T (e.g. THHTHH): ");

        std::vector<char> coins;
        bool valid = true;
        for (char symbol : line) {
            if (std::isspace(static_cast<unsigned char>(symbol))) {
                continue;
            }
            const char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(symbol)));
            if (upper != 'H' && upper != 'T') {
                valid = false;
                break;
            }
            coins.push_back(upper);
        }

        if (valid && !coins.empty()) {
            return coins;
        }
        std::cout << "Invalid row. Use only the letters H and T, at least one coin.\n";
    }
}

}  // namespace

void runTask1CustomInput() {
    utils::printBanner("COIN REMOVAL - CUSTOM INPUT");

    const std::vector<char> coins = readCoinRow();
    const CoinRemovalResult result = removeCoins(coins);

    std::cout << "\nn = " << coins.size() << '\n'
              << "Result: " << formatCoinRemovalResult(result) << '\n';
}

// ----- Task submenu ----------------------------------------------------------

void runTask1() {
    utils::runTaskMenu("COIN REMOVAL", runTask1CustomInput, runTask1Tests);
}
