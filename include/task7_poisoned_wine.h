// Task 7 - Poisoned Wine | Technique: Divide and Conquer | Owner: Mohamed Ismail Mohamed
// Official: designWineTests(testers: int) -> (possible: bool, schedule, decoder)
//   1000 barrels (0..999), poison kills exactly 30 days after tasting, feast on day 35
//   schedule: "tester T tastes these barrels on day D"
//   decoder:  deathDays[t] = day tester t died, or -1 if alive -> poisoned barrel (-1 = unknown)
#pragma once

#include <functional>
#include <string>
#include <vector>

const int NUM_BARRELS = 1000;
const int DAYS_UNTIL_DEATH = 30;
const int FEAST_DAY = 35;

struct TastingAssignment {
    int tester = 0;
    int day = 0;
    std::vector<int> barrels;
};

struct WineTestPlan {
    bool possible = false;
    std::vector<TastingAssignment> schedule;
    std::function<int(const std::vector<int>& deathDays)> decoder;
};

WineTestPlan designWineTests(int testers);                  // the algorithm
std::string formatWineTestPlan(const WineTestPlan& plan);   // result -> text

void runTask7CustomInput();
void runTask7Tests();  // in tests/task7_tests.cpp
void runTask7();       // task menu
