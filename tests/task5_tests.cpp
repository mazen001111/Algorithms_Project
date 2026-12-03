// Tests for Task 5 - King Arthur's Round Table (Student 5)
// Write the verified expected output in place of "" (empty = PENDING).
// It must match formatSeatingResult() exactly, e.g. "seating = [0, 1, 2]".

#include "task5_round_table.h"
#include "utils/test_utils.h"

void runTask5Tests() {
    utils::printTestHeader("ROUND TABLE TESTS");
    utils::TestSummary summary;

    // Test 1: 3 knights, all friends. TODO(Student 5)
    std::vector<std::vector<bool>> test1 = {
        {0, 1, 1},
        {1, 0, 1},
        {1, 1, 0},
    };
    utils::checkTest(summary, 1, "n = 3, all friends", "",
                     formatSeatingResult(seatKnights(test1)));

    // Test 2: 4 knights, all friends. TODO(Student 5)
    std::vector<std::vector<bool>> test2 = {
        {0, 1, 1, 1},
        {1, 0, 1, 1},
        {1, 1, 0, 1},
        {1, 1, 1, 0},
    };
    utils::checkTest(summary, 2, "n = 4, all friends", "",
                     formatSeatingResult(seatKnights(test2)));

    // Test 3: 6 knights, enemies are (0,3) (1,4) (2,5). TODO(Student 5)
    std::vector<std::vector<bool>> test3 = {
        {0, 1, 1, 0, 1, 1},
        {1, 0, 1, 1, 0, 1},
        {1, 1, 0, 1, 1, 0},
        {0, 1, 1, 0, 1, 1},
        {1, 0, 1, 1, 0, 1},
        {1, 1, 0, 1, 1, 0},
    };
    utils::checkTest(summary, 3, "n = 6, enemies (0,3) (1,4) (2,5)", "",
                     formatSeatingResult(seatKnights(test3)));

    utils::printTestSummary(summary);
}
