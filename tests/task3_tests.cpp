// Tests for Task 3 - Security Switches (Student 3)
// Write the verified expected output in place of "" (empty = PENDING).
// It must match formatSwitchesResult() exactly, e.g. "minMoves = 2, toggles = [0, 1]".

#include "task3_security_switches.h"
#include "utils/test_utils.h"

void runTask3Tests() {
    utils::printTestHeader("SECURITY SWITCHES TESTS");
    utils::TestSummary summary;

    // Test 1: TODO(Student 3)
    utils::checkTest(summary, 1, "n = 1", "", formatSwitchesResult(turnOffSwitches(1)));

    // Test 2: TODO(Student 3)
    utils::checkTest(summary, 2, "n = 2", "", formatSwitchesResult(turnOffSwitches(2)));

    // Test 3: TODO(Student 3)
    utils::checkTest(summary, 3, "n = 3", "", formatSwitchesResult(turnOffSwitches(3)));

    utils::printTestSummary(summary);
}
