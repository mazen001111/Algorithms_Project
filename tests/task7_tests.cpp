// Tests for Task 7 - Poisoned Wine (Student 7)
// Write the verified expected output in place of "" (empty = PENDING).
// It must match formatWineTestPlan() exactly.

#include "task7_poisoned_wine.h"
#include "utils/test_utils.h"

void runTask7Tests() {
    utils::printTestHeader("POISONED WINE TESTS");
    utils::TestSummary summary;

    // Test 1: ten testers (asked in the statement). TODO(Student 7)
    utils::checkTest(summary, 1, "testers = 10", "", formatWineTestPlan(designWineTests(10)));

    // Test 2: eight testers (asked in the statement). TODO(Student 7)
    utils::checkTest(summary, 2, "testers = 8", "", formatWineTestPlan(designWineTests(8)));

    // Test 3: TODO(Student 7) replace with your own case
    utils::checkTest(summary, 3, "testers = 1", "", formatWineTestPlan(designWineTests(1)));

    utils::printTestSummary(summary);
}
