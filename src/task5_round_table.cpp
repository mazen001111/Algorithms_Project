#include "task5_round_table.h"

#include <iostream>

#include "utils/console_utils.h"

// ===== The algorithm (Student 5) =====
vector<int> seatKnights(int n, const vector<vector<bool>>& friends) {
    vector<int> seating;
    // TODO(Student 5): Dynamic Programming algorithm. Use `n` and `friends`, fill `seating`. No cin/cout here.
    return seating;
}

// ===== Result -> text =====
string formatSeating(const vector<int>& seating) {
    return "seating = [" + utils::joinInts(seating) + "]";
}

// ===== Custom input =====

// Returns "" if the matrix follows the problem rules, otherwise the reason it doesn't.
static string checkFriends(const vector<vector<bool>>& friends) {
    int n = (int)friends.size();
    for (int i = 0; i < n; i++) {
        int count = 0;
        for (int j = 0; j < n; j++) {
            if (i == j) continue;
            if (friends[i][j] != friends[j][i]) {
                return "friendship must be mutual (check rows " + to_string(i) + " and " + to_string(j) + ").";
            }
            if (friends[i][j]) count++;
        }
        if (2 * count < n) {
            return "knight " + to_string(i) + " must be friends with at least half of the knights.";
        }
    }
    return "";
}

void runTask5CustomInput() {
    utils::printBanner("ROUND TABLE - CUSTOM INPUT");

    while (true) {
        int n = utils::readIntInRange("Enter the number of knights n (3..100): ", 3, 100);

        cout << "Enter " << n << " rows of " << n << " values (1 = friends, 0 = enemies).\n";
        vector<vector<bool>> friends(n, vector<bool>(n, false));
        for (int i = 0; i < n; i++) {
            vector<int> row = utils::readIntsOnLine("Row " + to_string(i) + ": ", n, 0, 1);
            for (int j = 0; j < n; j++) friends[i][j] = (row[j] == 1);
        }

        string error = checkFriends(friends);
        if (error.empty()) {
            vector<int> seating = seatKnights(n, friends);
            cout << "\nResult: " << formatSeating(seating) << '\n';
            return;
        }
        cout << "Invalid input: " << error << " Please enter the data again.\n\n";
    }
}

// ===== Task menu =====
void runTask5() {
    utils::runTaskMenu("KING ARTHUR'S ROUND TABLE", runTask5CustomInput, runTask5Tests);
}
