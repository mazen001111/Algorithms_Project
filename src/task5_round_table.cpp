#include "task5_round_table.h"

#include <iostream>
#include <limits>

#include "utils/console_utils.h"

// ----- Core algorithm --------------------------------------------------------

SeatingResult seatKnights(const FriendshipMatrix& friends) {
    // TODO(Student 5): Implement the Dynamic Programming algorithm.
    //   - Use only `friends`; never read from std::cin or print here.
    //   - Fill result.seating with all knights 0..n-1 in circular order so that
    //     every pair of neighbours (including the last and the first) are friends.
    (void)friends;  // Remove this line once `friends` is used.

    SeatingResult result;
    return result;
}

// ----- Output formatting -----------------------------------------------------

std::string formatSeatingResult(const SeatingResult& result) {
    return "seating = [" + utils::joinInts(result.seating) + "]";
}

// ----- Input validation ------------------------------------------------------

std::string validateFriendshipMatrix(const FriendshipMatrix& friends) {
    const int n = static_cast<int>(friends.size());
    if (n < kMinKnights) {
        return "There must be more than 2 knights.";
    }
    for (int i = 0; i < n; ++i) {
        if (static_cast<int>(friends[i].size()) != n) {
            return "The friendship matrix must be n x n.";
        }
    }
    for (int i = 0; i < n; ++i) {
        int friendCount = 0;
        for (int j = 0; j < n; ++j) {
            if (i == j) {
                continue;
            }
            if (friends[i][j] != friends[j][i]) {
                return "Friendship must be mutual: entries (" + std::to_string(i) + "," +
                       std::to_string(j) + ") and (" + std::to_string(j) + "," +
                       std::to_string(i) + ") differ.";
            }
            if (friends[i][j]) {
                ++friendCount;
            }
        }
        if (2 * friendCount < n) {
            return "Knight " + std::to_string(i) + " has " + std::to_string(friendCount) +
                   " friend(s); each knight must be friends with at least half of the n knights.";
        }
    }
    return "";
}

// ----- Custom input ----------------------------------------------------------

namespace {

FriendshipMatrix readFriendshipMatrix(int n) {
    std::cout << "Enter the friendship matrix: " << n << " rows of " << n
              << " values (1 = friends, 0 = enemies). The diagonal is ignored.\n";

    FriendshipMatrix friends(n, std::vector<bool>(n, false));
    for (int i = 0; i < n; ++i) {
        const std::vector<int> row =
            utils::readIntsOnLine("Row " + std::to_string(i) + ": ", n, 0, 1);
        for (int j = 0; j < n; ++j) {
            friends[i][j] = (row[j] == 1);
        }
    }
    return friends;
}

}  // namespace

void runTask5CustomInput() {
    utils::printBanner("ROUND TABLE - CUSTOM INPUT");

    while (true) {
        const int n = utils::readIntInRange(
            "Enter the number of knights n (>= " + std::to_string(kMinKnights) + "): ",
            kMinKnights, std::numeric_limits<int>::max());

        const FriendshipMatrix friends = readFriendshipMatrix(n);
        const std::string error = validateFriendshipMatrix(friends);
        if (!error.empty()) {
            std::cout << "Invalid input: " << error << "\nPlease enter the data again.\n\n";
            continue;
        }

        const SeatingResult result = seatKnights(friends);
        std::cout << "\nResult: " << formatSeatingResult(result) << '\n';
        return;
    }
}

// ----- Task submenu ----------------------------------------------------------

void runTask5() {
    utils::runTaskMenu("KING ARTHUR'S ROUND TABLE", runTask5CustomInput, runTask5Tests);
}
