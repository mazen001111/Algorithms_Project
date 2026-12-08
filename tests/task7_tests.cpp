// Tests for Task 7 - Poisoned Wine (Mohamed Ismail Mohamed)
// Barrels are 0..999, testers are zero-based, day 0 is the first tasting day.
// deathDays[t] = the day tester t died, or -1 if he is still alive.
// The small cases were traced by hand (shown under each test). verifyPlan() checks a whole plan:
// it poisons every barrel in turn, works out who dies and when, and asks the decoder for the barrel.

#include "task7_poisoned_wine.h"
#include "utils/test_utils.h"

#include <algorithm>
#include <vector>

namespace {

// Poisons each of the 1000 barrels in turn and checks that the decoder finds it, and that every
// tester dies before the feast. Also reports how many testers and tasting days the plan uses.
string verifyPlan(int testers) {
    WineTestPlan plan = designWineTests(testers);
    if (!plan.possible || !plan.decoder) return "possible = false";

    int usedTesters = 0, usedDays = 0, lastDeath = -1, found = 0;
    for (const TastingAssignment& entry : plan.schedule) {
        usedTesters = max(usedTesters, entry.tester + 1);
        usedDays = max(usedDays, entry.day + 1);
    }

    for (int poisoned = 0; poisoned < NUM_BARRELS; poisoned++) {
        vector<int> deathDays(testers, -1);
        for (const TastingAssignment& entry : plan.schedule) {
            if (find(entry.barrels.begin(), entry.barrels.end(), poisoned) == entry.barrels.end())
                continue;
            int death = entry.day + DAYS_UNTIL_DEATH;  // the earliest tasting decides
            if (deathDays[entry.tester] == -1 || death < deathDays[entry.tester])
                deathDays[entry.tester] = death;
        }
        for (int d : deathDays) lastDeath = max(lastDeath, d);
        if (plan.decoder(deathDays) == poisoned) found++;
    }

    return "possible = true, testers used = " + to_string(usedTesters) +
           ", tasting days = " + to_string(usedDays) +
           ", barrels found = " + to_string(found) + " / " + to_string(NUM_BARRELS) +
           ", last death = day " + to_string(lastDeath) +
           (lastDeath < FEAST_DAY ? " (before the feast)" : " (TOO LATE)");
}

// Describes what one tester tastes: for every tasting day, how many barrels and the range.
string describeTester(int testers, int tester) {
    WineTestPlan plan = designWineTests(testers);
    string text = "tester " + to_string(tester) + ":";
    for (const TastingAssignment& entry : plan.schedule) {
        if (entry.tester != tester) continue;
        text += " day " + to_string(entry.day) + " -> " + to_string(entry.barrels.size()) +
                " barrels (" + to_string(entry.barrels.front()) + ".." +
                to_string(entry.barrels.back()) + ")";
    }
    return text;
}

string decode(int testers, const vector<int>& deathDays) {
    WineTestPlan plan = designWineTests(testers);
    return "poisoned barrel = " + to_string(plan.decoder(deathDays));
}

}  // namespace

void runTask7Tests() {
    utils::printTestHeader("POISONED WINE TESTS");
    utils::TestSummary summary;

    // Test 1: ten testers. 2^10 = 1024 >= 1000, so one tasting day is enough: everybody tastes on
    // day 0, and every tester splits the barrels into 2 halves (one schedule entry per tester).
    utils::checkTest(summary, 1, "testers = 10",
                     "possible = true, schedule entries = 10, decoder = provided",
                     formatWineTestPlan(designWineTests(10)));

    // Test 2: ten testers, the first split. 1000 barrels -> groups 0..499 and 500..999.
    // Tester 0 drinks the second half on day 0.
    utils::checkTest(summary, 2, "testers = 10, what tester 0 tastes",
                     "tester 0: day 0 -> 500 barrels (500..999)",
                     describeTester(10, 0));

    // Test 3: ten testers, decoding by hand. Testers 0 and 9 die on day 30, the rest live.
    //   0..999 -t0 dead-> 500..999 -t1 alive-> 500..749 -> 500..624 -> 500..562 -> 500..531
    //   -> 500..515 -> 500..507 -> 500..503 -> 500..501 -t9 dead-> 501
    utils::checkTest(summary, 3, "testers = 10, testers 0 and 9 died on day 30",
                     "poisoned barrel = 501",
                     decode(10, {30, -1, -1, -1, -1, -1, -1, -1, -1, 30}));

    // Test 4: ten testers, every barrel poisoned in turn. All deaths come on day 30.
    utils::checkTest(summary, 4, "testers = 10 (verified)",
                     "possible = true, testers used = 10, tasting days = 1, barrels found = 1000 / 1000, "
                     "last death = day 30 (before the feast)",
                     verifyPlan(10));

    // Test 5: eight testers. 2^8 = 256 < 1000, but with 2 tasting days each tester has 3 results
    // (alive / dies day 30 / dies day 31), and 3^8 = 6561 >= 1000. Tester 0's split:
    // 0..333 (not tasted), 334..667 (day 0), 668..999 (day 1).
    utils::checkTest(summary, 5, "testers = 8, what tester 0 tastes",
                     "tester 0: day 0 -> 334 barrels (334..667) day 1 -> 332 barrels (668..999)",
                     describeTester(8, 0));

    // Test 6: eight testers, decoding by hand. Tester 0 dies on day 31 -> he drank it on day 1
    // -> group 668..999. Everybody else lives -> always the first group -> barrel 668.
    utils::checkTest(summary, 6, "testers = 8, tester 0 died on day 31",
                     "poisoned barrel = 668",
                     decode(8, {31, -1, -1, -1, -1, -1, -1, -1}));

    // Test 7: eight testers, every barrel poisoned in turn. 3^7 = 2187 >= 1000, so only 7 of the
    // 8 testers are needed. The last deaths come on day 31.
    utils::checkTest(summary, 7, "testers = 8 (verified)",
                     "possible = true, testers used = 7, tasting days = 2, barrels found = 1000 / 1000, "
                     "last death = day 31 (before the feast)",
                     verifyPlan(8));

    // Test 8: four testers, the fewest that work. 5^4 = 625 < 1000, 6^4 = 1296 >= 1000, so all
    // 5 tasting days (0..4) are needed. The last possible death is day 34, one day before the feast.
    utils::checkTest(summary, 8, "testers = 4 (verified)",
                     "possible = true, testers used = 4, tasting days = 5, barrels found = 1000 / 1000, "
                     "last death = day 34 (before the feast)",
                     verifyPlan(4));

    // Test 9: three testers are not enough. Each one has at most 6 results (alive, or dies on day
    // 30..34), and 6^3 = 216 < 1000.
    utils::checkTest(summary, 9, "testers = 3",
                     "possible = false, schedule entries = 0, decoder = none",
                     formatWineTestPlan(designWineTests(3)));

    // Test 10: impossible death report. With 10 testers everybody tastes on day 0, so nobody can
    // die on day 33 -> the decoder returns -1.
    utils::checkTest(summary, 10, "testers = 10, tester 0 died on day 33 (invalid)",
                     "poisoned barrel = -1",
                     decode(10, {33, -1, -1, -1, -1, -1, -1, -1, -1, -1}));

    utils::printTestSummary(summary);
}
