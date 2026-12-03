// Task 5 - King Arthur's Round Table | Technique: Dynamic Programming | Owner: Ahmed Eid Fares
// Official: seatKnights(n: int, friends: bool[][]) -> seating: int[]
//   knights are 0..n-1, n > 2
//   friends[i][j] == true means i and j are friends (mutual)
//   each knight is friends with at least half of the knights
//   seating: knights in order around the table (last sits next to first)
#pragma once

#include <iostream>
#include <string>
#include <vector>

using namespace std;

vector<int> seatKnights(int n, const vector<vector<bool>>& friends);  // the algorithm
string formatSeating(const vector<int>& seating);                         // result -> text

void runTask5CustomInput();
void runTask5Tests();  // in tests/task5_tests.cpp
void runTask5();       // task menu
