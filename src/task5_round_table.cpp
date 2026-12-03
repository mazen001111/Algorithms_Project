#include "task5_round_table.h"

#include <algorithm>
#include <iostream>

#include "utils/console_utils.h"

// ===== The algorithm (Student 5) =====
//
// Technique: Dynamic Programming over subsets (Held-Karp style).
//
// A valid seating is a cycle through all knights where neighbours are friends.
// Because every knight is friends with at least half of the knights, Dirac's theorem
// guarantees that such a cycle always exists.
//
// State:      reach[mask] = set of knights (as a bitmask) who can sit LAST in a row
//             that starts at knight 0 and seats exactly the knights in `mask`.
// Base:       reach[{0}] = {0}.
// Transition: knight v (not in mask) can extend `mask` if v is friends with at least
//             one knight in reach[mask]  ->  v is added to reach[mask | v].
// Answer:     any v in reach[all knights] who is also friends with knight 0
//             closes the circle; the row is rebuilt by walking the table backwards.
//
// Time O(2^n * n), space O(2^n). Practical for n <= MAX_KNIGHTS.
std::vector<int> seatKnights(int n, const std::vector<std::vector<bool>>& friends) {
    std::vector<int> seating;
    if (n < 3 || n > MAX_KNIGHTS) return seating;

    // friend lists as bitmasks for fast set operations
    std::vector<unsigned> adj(n, 0);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (i != j && friends[i][j]) adj[i] |= 1u << j;

    const unsigned full = (1u << n) - 1;
    std::vector<unsigned> reach(full + 1, 0);
    reach[1] = 1;  // only knight 0 seated, and he is the last one

    // Masks grow numerically, so every sub-problem is solved before it is needed.
    for (unsigned mask = 1; mask <= full; mask++) {
        if (reach[mask] == 0 || !(mask & 1)) continue;
        for (int v = 1; v < n; v++) {
            if (mask & (1u << v)) continue;
            if (adj[v] & reach[mask]) reach[mask | (1u << v)] |= 1u << v;
        }
    }

    // Find the knight who can sit last and also sits next to knight 0.
    unsigned closing = reach[full] & adj[0];
    if (closing == 0) return seating;  // cannot happen for valid input
    int last = 0;
    while (!(closing & (1u << last))) last++;

    // Walk back through the table to rebuild the order.
    unsigned mask = full;
    int cur = last;
    while (cur != 0) {
        seating.push_back(cur);
        unsigned prevMask = mask ^ (1u << cur);
        unsigned candidates = reach[prevMask] & adj[cur];
        int prev = 0;
        while (!(candidates & (1u << prev))) prev++;
        mask = prevMask;
        cur = prev;
    }
    seating.push_back(0);
    std::reverse(seating.begin(), seating.end());
    return seating;
}

// ===== Result -> text =====
std::string formatSeating(const std::vector<int>& seating) {
    return "seating = [" + utils::joinInts(seating) + "]";
}

// ===== Custom input =====

// Returns "" if the matrix follows the problem rules, otherwise the reason it doesn't.
static std::string checkFriends(const std::vector<std::vector<bool>>& friends) {
    int n = (int)friends.size();
    for (int i = 0; i < n; i++) {
        int count = 0;
        for (int j = 0; j < n; j++) {
            if (i == j) continue;
            if (friends[i][j] != friends[j][i]) {
                return "friendship must be mutual (check rows " + std::to_string(i) + " and " + std::to_string(j) + ").";
            }
            if (friends[i][j]) count++;
        }
        if (2 * count < n) {
            return "knight " + std::to_string(i) + " must be friends with at least half of the knights.";
        }
    }
    return "";
}

void runTask5CustomInput() {
    utils::printBanner("ROUND TABLE - CUSTOM INPUT");

    while (true) {
        int n = utils::readIntInRange("Enter the number of knights n (3.." + std::to_string(MAX_KNIGHTS) + "): ", 3, MAX_KNIGHTS);

        std::cout << "Enter " << n << " rows of " << n << " values (1 = friends, 0 = enemies).\n";
        std::vector<std::vector<bool>> friends(n, std::vector<bool>(n, false));
        for (int i = 0; i < n; i++) {
            std::vector<int> row = utils::readIntsOnLine("Row " + std::to_string(i) + ": ", n, 0, 1);
            for (int j = 0; j < n; j++) friends[i][j] = (row[j] == 1);
        }

        std::string error = checkFriends(friends);
        if (error.empty()) {
            std::vector<int> seating = seatKnights(n, friends);
            std::cout << "\nResult: " << formatSeating(seating) << '\n';
            return;
        }
        std::cout << "Invalid input: " << error << " Please enter the data again.\n\n";
    }
}

// ===== Task menu =====
void runTask5() {
    utils::runTaskMenu("KING ARTHUR'S ROUND TABLE", runTask5CustomInput, runTask5Tests);
}
