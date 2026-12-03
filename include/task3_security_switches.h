// Task 3 - Security Switches | Technique: Decrease and Conquer | Owner: Hussein Mohamed Hussein
// Official: turnOffSwitches(n: int) -> (minMoves: int, toggles: int[])
//   switches are zero-based: 0 = leftmost, n-1 = rightmost
//   toggles: the switch toggled at each move, in order
#pragma once

#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct SwitchesResult {
    int minMoves = 0;
    vector<int> toggles;
};

SwitchesResult turnOffSwitches(int n);                           // the algorithm
string formatSwitchesResult(const SwitchesResult& result);  // result -> text

void runTask3CustomInput();
void runTask3Tests();  // in tests/task3_tests.cpp
void runTask3();       // task menu
