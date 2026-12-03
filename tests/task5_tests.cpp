// Tests for Task 5 - King Arthur's Round Table (Student 5)
// Each expected string matches formatSeating() exactly.

#include "task5_round_table.h"
#include "utils/test_utils.h"

void runTask5Tests() {
    utils::printTestHeader("ROUND TABLE TESTS");
    utils::TestSummary summary;

    // Test 1: 3 knights, all friends.
    std::vector<std::vector<bool>> test1 = {
        {0, 1, 1},
        {1, 0, 1},
        {1, 1, 0},
    };
    utils::checkTest(summary, 1, "n = 3, all friends", "seating = [0, 2, 1]",
                     formatSeating(seatKnights(3, test1)));

    // Test 2: 4 knights, all friends.
    std::vector<std::vector<bool>> test2 = {
        {0, 1, 1, 1},
        {1, 0, 1, 1},
        {1, 1, 0, 1},
        {1, 1, 1, 0},
    };
    utils::checkTest(summary, 2, "n = 4, all friends", "seating = [0, 3, 2, 1]",
                     formatSeating(seatKnights(4, test2)));

    // Test 3: 6 knights, enemies are (0,3) (1,4) (2,5).
    std::vector<std::vector<bool>> test3 = {
        {0, 1, 1, 0, 1, 1},
        {1, 0, 1, 1, 0, 1},
        {1, 1, 0, 1, 1, 0},
        {0, 1, 1, 0, 1, 1},
        {1, 0, 1, 1, 0, 1},
        {1, 1, 0, 1, 1, 0},
    };
    utils::checkTest(summary, 3, "n = 6, enemies (0,3) (1,4) (2,5)", "seating = [0, 5, 4, 3, 2, 1]",
                     formatSeating(seatKnights(6, test3)));

    // Test 4: 5 knights, enemies are (0,1) and (2,3). Everyone has 3 friends (>= 5/2).
    std::vector<std::vector<bool>> test4 = {
        {0, 0, 1, 1, 1},
        {0, 0, 1, 1, 1},
        {1, 1, 0, 0, 1},
        {1, 1, 0, 0, 1},
        {1, 1, 1, 1, 0},
    };
    utils::checkTest(summary, 4, "n = 5, enemies (0,1) (2,3)", "seating = [0, 4, 3, 1, 2]",
                     formatSeating(seatKnights(5, test4)));

    // Test 5: 8 knights, boundary case. Knights 0-3 and 4-7 are two groups; each knight
    // is friends only with the other group (exactly n/2 = 4 friends). The seating must alternate.
    std::vector<std::vector<bool>> test5(8, std::vector<bool>(8, false));
    for (int i = 0; i < 4; i++)
        for (int j = 4; j < 8; j++) test5[i][j] = test5[j][i] = true;
    utils::checkTest(summary, 5, "n = 8, groups {0-3} and {4-7}, friends only across groups", "seating = [0, 7, 3, 6, 2, 5, 1, 4]",
                     formatSeating(seatKnights(8, test5)));

    utils::printTestSummary(summary);
}
