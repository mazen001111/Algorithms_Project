// Task 5 - King Arthur's Round Table
// Required technique: Dynamic Programming
// Official function:  seatKnights(n: int, friends: bool[][]) -> seating: int[]
// Owner: Student 5 (see README.md)
//
// Problem constraints (from the specification):
//   - n > 2 knights.
//   - Friendship is mutual: friends[i][j] == friends[j][i].
//   - Each knight is friends with at least half of all n knights.
//
// Representation decisions:
//   - Knights are numbered 0 .. n-1. n is friends.size(), so it is not passed separately.
//   - friends is an n x n matrix; friends[i][j] == true means i and j are friends.
//     The diagonal (friends[i][i]) is ignored.
//   - "At least half" is checked as 2 * (number of friends of i, excluding i) >= n.
//     The owner may refine this interpretation; update the validation if so.
//   - seating lists the knights in order around the table; seating[n-1] sits
//     next to seating[0].
#pragma once

#include <string>
#include <vector>

constexpr int kMinKnights = 3;

using FriendshipMatrix = std::vector<std::vector<bool>>;

struct SeatingResult {
    std::vector<int> seating;
};

// Core algorithm (Dynamic Programming). No console input/output allowed inside.
SeatingResult seatKnights(const FriendshipMatrix& friends);

// Output formatting helper, shared by custom input and tests.
std::string formatSeatingResult(const SeatingResult& result);

// Checks the input constraints listed above. Returns an empty string when valid,
// otherwise a message describing the first problem found.
std::string validateFriendshipMatrix(const FriendshipMatrix& friends);

// Custom input mode.
void runTask5CustomInput();

// Automated testing mode (defined in tests/task5_tests.cpp).
void runTask5Tests();

// Task submenu.
void runTask5();
