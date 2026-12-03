#include "task5_round_table.h"

#include <iostream>

#include "utils/console_utils.h"

// ===== The algorithm (Student 5) =====
std::vector<int> seatKnights(int n, const std::vector<std::vector<bool>>& friends) {
    std::vector<int> seating;
    // TODO(Student 5): Dynamic Programming algorithm. Use `n` and `friends`, fill `seating`. No cin/cout here.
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
        int n = utils::readIntInRange("Enter the number of knights n (3..100): ", 3, 100);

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
