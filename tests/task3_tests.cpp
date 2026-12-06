// Tests for Task 3 - Security Switches (Hussein Mohamed Hussein)
// Switches are zero-based: 0 = leftmost, n-1 = rightmost (always free to toggle).
// The small cases were traced by hand (shown under each test) and all of them were checked
// against a breadth-first search over every on/off state, which finds the true minimum.

#include "task3_security_switches.h"
#include "utils/test_utils.h"

#include <vector>

namespace {

// Replays the toggles from "all on" and reports whether every move was legal, whether all
// switches end up off, and the number of moves. Used for inputs too long to write out by hand.
string replaySwitches(int n, const SwitchesResult& result) {
    vector<bool> on(n, true);
    bool legal = (result.minMoves == static_cast<int>(result.toggles.size()));
    for (int s : result.toggles) {
        if (s < 0 || s >= n) {
            legal = false;
            break;
        }
        if (s < n - 1) {  // needs s+1 on and every switch right of s+1 off
            bool ok = on[s + 1];
            for (int j = s + 2; j < n && ok; j++) ok = !on[j];
            if (!ok) {
                legal = false;
                break;
            }
        }
        on[s] = !on[s];
    }
    bool allOff = true;
    for (bool b : on) allOff = allOff && !b;
    return string("legal = ") + (legal ? "true" : "false") +
           ", allOff = " + (allOff ? "true" : "false") +
           ", minMoves = " + to_string(result.minMoves);
}

}  // namespace

void runTask3Tests() {
    utils::printTestHeader("SECURITY SWITCHES TESTS");
    utils::TestSummary summary;

    // Test 1: a single switch is the rightmost one, so it can be turned off directly.
    // 1 -> 0
    utils::checkTest(summary, 1, "n = 1",
                     "minMoves = 1, toggles = [0]",
                     formatSwitchesResult(turnOffSwitches(1)));

    // Test 2: switch 0 is legal at once (switch 1 is on, nothing to its right).
    // 11 -> 01 -> 00
    utils::checkTest(summary, 2, "n = 2",
                     "minMoves = 2, toggles = [0, 1]",
                     formatSwitchesResult(turnOffSwitches(2)));

    // Test 3: switch 2 must go off first so that switch 0 becomes legal, then comes back on.
    // 111 -> 110 -> 010 -> 011 -> 001 -> 000
    utils::checkTest(summary, 3, "n = 3",
                     "minMoves = 5, toggles = [2, 0, 2, 1, 2]",
                     formatSwitchesResult(turnOffSwitches(3)));

    // Test 4: 1111 -> 1101 -> 1100 -> 0100 -> 0101 -> 0111 -> 0110 -> 0010 -> 0011 -> 0001 -> 0000
    utils::checkTest(summary, 4, "n = 4",
                     "minMoves = 10, toggles = [2, 3, 0, 3, 2, 3, 1, 3, 2, 3]",
                     formatSwitchesResult(turnOffSwitches(4)));

    // Test 5: odd n, 21 = (2^6 - 1) / 3 moves.
    utils::checkTest(summary, 5, "n = 5",
                     "minMoves = 21, toggles = [4, 2, 4, 3, 4, 0, 4, 3, 4, 2, 4, 3, 4, 1, 4, 3, 4, 2, 4, 3, 4]",
                     formatSwitchesResult(turnOffSwitches(5)));

    // Test 6: edge case, no switches -> no moves.
    utils::checkTest(summary, 6, "n = 0",
                     "minMoves = 0, toggles = []",
                     formatSwitchesResult(turnOffSwitches(0)));

    // Test 7: n = 10, replayed move by move. (2^11 - 2) / 3 = 682 moves.
    utils::checkTest(summary, 7, "n = 10 (replayed)",
                     "legal = true, allOff = true, minMoves = 682",
                     replaySwitches(10, turnOffSwitches(10)));

    // Test 8: n = 20, the largest custom input, replayed. (2^21 - 2) / 3 = 699050 moves.
    utils::checkTest(summary, 8, "n = 20 (replayed)",
                     "legal = true, allOff = true, minMoves = 699050",
                     replaySwitches(20, turnOffSwitches(20)));

    utils::printTestSummary(summary);
}
