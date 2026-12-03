#include "task1_coin_removal.h"

#include <cctype>
#include <iostream>

#include "utils/console_utils.h"

// ===== The algorithm (Student 1) =====
CoinRemovalResult removeCoins(int n, const std::vector<char>& coins) {
    CoinRemovalResult result;
    // TODO(Student 1): Greedy algorithm. Use `n` and `coins`, fill `result`. No cin/cout here.
    return result;
}

// ===== Result -> text =====
std::string formatCoinRemovalResult(const CoinRemovalResult& result) {
    std::string possible = result.possible ? "true" : "false";
    return "possible = " + possible + ", flips = [" + utils::joinInts(result.flips) + "]";
}

// ===== Custom input =====
void runTask1CustomInput() {
    utils::printBanner("COIN REMOVAL - CUSTOM INPUT");

    std::vector<char> coins;
    while (coins.empty()) {
        std::string line = utils::readLine("Enter the coins as H/T (e.g. THHTHH): ");
        for (char c : line) {
            c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
            if (c == 'H' || c == 'T') {
                coins.push_back(c);
            } else if (c != ' ') {
                std::cout << "Invalid row. Use only the letters H and T.\n";
                coins.clear();
                break;
            }
        }
    }

    CoinRemovalResult result = removeCoins((int)coins.size(), coins);
    std::cout << "\nResult: " << formatCoinRemovalResult(result) << '\n';
}

// ===== Task menu =====
void runTask1() {
    utils::runTaskMenu("COIN REMOVAL", runTask1CustomInput, runTask1Tests);
}
