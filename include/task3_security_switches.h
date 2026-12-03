// Task 3 - Security Switches
// Required technique: Decrease and Conquer
// Official function:  turnOffSwitches(n: int) -> (minMoves: int, toggles: int[])
// Owner: Student 3 (see README.md)
//
// Representation decisions:
//   - Switches are numbered with zero-based indices from left to right:
//     switch 0 is the leftmost, switch n - 1 is the rightmost.
//   - toggles lists the index of the switch toggled in each move, in order,
//     so minMoves == toggles.size() for a correct answer.
//   - kMaxSwitches is a PRACTICAL limit for console input only (the number of
//     moves grows exponentially with n). It is not part of the specification;
//     the owner may change it.
#pragma once

#include <string>
#include <vector>

constexpr int kMinSwitches = 1;
constexpr int kMaxSwitches = 20;  // practical limit, see note above

struct SwitchesResult {
    int minMoves = 0;
    std::vector<int> toggles;
};

// Core algorithm (Decrease and Conquer). No console input/output allowed inside.
SwitchesResult turnOffSwitches(int n);

// Output formatting helper, shared by custom input and tests.
std::string formatSwitchesResult(const SwitchesResult& result);

// Custom input mode.
void runTask3CustomInput();

// Automated testing mode (defined in tests/task3_tests.cpp).
void runTask3Tests();

// Task submenu.
void runTask3();
