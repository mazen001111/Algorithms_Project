// Task 7 - Poisoned Wine
// Required technique: Divide and Conquer
// Official function:  designWineTests(testers: int) -> (possible: bool, schedule, decoder)
// Owner: Student 7 (see README.md)
//
// Problem data (from the specification):
//   - 1,000 barrels, exactly one is poisoned.
//   - Poison kills exactly 30 days after tasting (any amount).
//   - The feast is in five weeks (35 days).
//   - The questions: is it possible with 10 testers? With 8 testers?
//
// Representation decisions:
//   - Barrels are numbered 0 .. 999 and testers 0 .. testers-1.
//   - Days are counted from today (day 0); the feast is on day kFeastDay.
//   - schedule: a list of tasting assignments "tester T tastes these barrels on day D".
//   - Observation given to the decoder: deathDays[t] = the day tester t died,
//     or kTesterSurvived (-1) if tester t is still alive at the feast.
//   - decoder: a function from those observations to the poisoned barrel number,
//     returning kUnknownBarrel (-1) if the observations do not identify one.
//   - When possible == false, schedule is empty and decoder may be empty.
#pragma once

#include <functional>
#include <string>
#include <vector>

constexpr int kNumBarrels = 1000;
constexpr int kDaysUntilDeath = 30;
constexpr int kFeastDay = 35;
constexpr int kTesterSurvived = -1;
constexpr int kUnknownBarrel = -1;
constexpr int kMinTesters = 1;
constexpr int kMaxTesters = kNumBarrels;  // more testers than barrels is never needed

struct TastingAssignment {
    int tester = 0;
    int day = 0;
    std::vector<int> barrels;
};

using WineDecoder = std::function<int(const std::vector<int>& deathDays)>;

struct WineTestPlan {
    bool possible = false;
    std::vector<TastingAssignment> schedule;
    WineDecoder decoder;
};

// Core algorithm (Divide and Conquer). No console input/output allowed inside.
WineTestPlan designWineTests(int testers);

// Output formatting helper, shared by custom input and tests.
std::string formatWineTestPlan(const WineTestPlan& plan);

// Custom input mode.
void runTask7CustomInput();

// Automated testing mode (defined in tests/task7_tests.cpp).
void runTask7Tests();

// Task submenu.
void runTask7();
