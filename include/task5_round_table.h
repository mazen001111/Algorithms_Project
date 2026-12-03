// Task 5 - King Arthur's Round Table | Technique: Dynamic Programming | Owner: Student 5
// Official: seatKnights(n, friends) -> seating
//   knights are 0..n-1, n > 2  (n = friends.size())
//   friends[i][j] == true means i and j are friends (mutual)
//   each knight is friends with at least half of the knights
//   seating: knights in order around the table (last sits next to first)
#pragma once

#include <string>
#include <vector>

struct SeatingResult {
    std::vector<int> seating;
};

SeatingResult seatKnights(const std::vector<std::vector<bool>>& friends);  // the algorithm
std::string formatSeatingResult(const SeatingResult& result);             // result -> text

void runTask5CustomInput();
void runTask5Tests();  // in tests/task5_tests.cpp
void runTask5();       // task menu
