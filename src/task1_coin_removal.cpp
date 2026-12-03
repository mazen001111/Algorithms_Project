#include "task1_coin_removal.h"

#include <cctype>
#include <iostream>

#include "utils/console_utils.h"

// The algorithm (Coin Removal )
// Greedy rule: always remove the LEFTMOST heads-up coin that is still on the table.
// A row can be cleared exactly when it starts with an ODD number of heads.
CoinRemovalResult removeCoins(int n, const vector<char>& coins) {
    CoinRemovalResult result;

    // 1. Count the heads. An even count can never be cleared.
    int heads = 0;
    for (int i = 0; i < n; i++) {
        if (coins[i] == 'H') heads++;
    }
    if (heads % 2 == 0) {
        result.possible = false;
        return result;
    }

    // 2. Simulate the greedy rule.
    vector<char> face(coins.begin(), coins.begin() + n);  // current side of each coin
    vector<bool> removed(n, false);

    for (int step = 0; step < n; step++) {
        // Find the leftmost heads-up coin still on the table.
        int pick = -1;
        for (int i = 0; i < n; i++) {
            if (!removed[i] && face[i] == 'H') {
                pick = i;
                break;
            }
        }

        // Remove it and flip its ORIGINAL neighbours, if they are still there.
        removed[pick] = true;
        result.flips.push_back(pick);
        if (pick - 1 >= 0 && !removed[pick - 1]) face[pick - 1] = (face[pick - 1] == 'H') ? 'T' : 'H';
        if (pick + 1 < n && !removed[pick + 1]) face[pick + 1] = (face[pick + 1] == 'H') ? 'T' : 'H';
    }

    result.possible = true;
    return result;
}

// ===== Result -> text =====
string formatCoinRemovalResult(const CoinRemovalResult& result) {
    string possible = result.possible ? "true" : "false";
    return "possible = " + possible + ", flips = [" + utils::joinInts(result.flips) + "]";
}

// ===== Custom input =====
void runTask1CustomInput() {
    utils::printBanner("COIN REMOVAL - CUSTOM INPUT");

    vector<char> coins;
    while (coins.empty()) {
        string line = utils::readLine("Enter the coins as H/T (e.g. THHTHH): ");
        for (char c : line) {
            c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
            if (c == 'H' || c == 'T') {
                coins.push_back(c);
            } else if (c != ' ') {
                cout << "Invalid row. Use only the letters H and T.\n";
                coins.clear();
                break;
            }
        }
    }

    CoinRemovalResult result = removeCoins((int)coins.size(), coins);
    cout << "\nResult: " << formatCoinRemovalResult(result) << '\n';
}

// ===== Task menu =====
void runTask1() {
    utils::runTaskMenu("COIN REMOVAL", runTask1CustomInput, runTask1Tests);
}
