#include "task3_security_switches.h"

#include <iostream>
#include <vector>

#include "utils/console_utils.h"

// ===== The algorithm (Student 3) =====
//
// Key observation: whether switch i may be toggled depends only on the switches to its right.
// So the rightmost k switches (indices n-k .. n-1) form a self-contained subproblem of size k.
//
// Decrease and Conquer: to change the leftmost switch of the block, s = n-k, the rest of the
// block must look like "1 0 0 ... 0" (s+1 on, everything right of it off). So:
//
//   turnOff(k): all k on  -> all k off
//       turnOff(k-2)   clear the k-2 rightmost switches, leaving s+1 on
//       toggle s       legal now: s+1 is on, everything right of it is off
//       turnOn(k-2)    restore the k-2 rightmost switches
//       turnOff(k-1)   the remaining k-1 switches are all on, so this is the same problem
//
//   turnOn(k): all k off -> all k on (the same steps, in reverse order)
//       turnOn(k-1), turnOff(k-2), toggle s, turnOn(k-2)
//
//   Base cases: k = 0 does nothing; k = 1 toggles the rightmost switch, which is always legal.
//
// Each step is forced: switch s can only be toggled in that one configuration, so the
// sequence is the shortest possible. Its length is (2^(n+1) - 1) / 3 for odd n and
// (2^(n+1) - 2) / 3 for even n.

namespace {

void turnOnBlock(int n, int k, vector<int>& toggles);

// Turns off the k rightmost switches, which are all on.
void turnOffBlock(int n, int k, vector<int>& toggles) {
    if (k <= 0) return;
    if (k == 1) {
        toggles.push_back(n - 1);
        return;
    }
    turnOffBlock(n, k - 2, toggles);
    toggles.push_back(n - k);
    turnOnBlock(n, k - 2, toggles);
    turnOffBlock(n, k - 1, toggles);
}

// Turns on the k rightmost switches, which are all off.
void turnOnBlock(int n, int k, vector<int>& toggles) {
    if (k <= 0) return;
    if (k == 1) {
        toggles.push_back(n - 1);
        return;
    }
    turnOnBlock(n, k - 1, toggles);
    turnOffBlock(n, k - 2, toggles);
    toggles.push_back(n - k);
    turnOnBlock(n, k - 2, toggles);
}

}  // namespace

SwitchesResult turnOffSwitches(int n) {
    SwitchesResult result;
    if (n <= 0) return result;  // no switches: nothing to do

    turnOffBlock(n, n, result.toggles);
    result.minMoves = static_cast<int>(result.toggles.size());
    return result;
}

// ===== Result -> text =====
string formatSwitchesResult(const SwitchesResult& result) {
    return "minMoves = " + to_string(result.minMoves) +
           ", toggles = [" + utils::joinInts(result.toggles) + "]";
}

// ===== Custom input =====
void runTask3CustomInput() {
    utils::printBanner("SECURITY SWITCHES - CUSTOM INPUT");

    // 20 is only a practical limit (the number of moves grows very fast).
    int n = utils::readIntInRange("Enter the number of switches n (1..20): ", 1, 20);

    SwitchesResult result = turnOffSwitches(n);
    cout << "\nResult: " << formatSwitchesResult(result) << '\n';
}

// ===== Task menu =====
void runTask3() {
    utils::runTaskMenu("SECURITY SWITCHES", runTask3CustomInput, runTask3Tests);
}
