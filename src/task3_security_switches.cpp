#include "task3_security_switches.h"

#include <iostream>

#include "utils/console_utils.h"

// ===== The algorithm (Student 3) =====
SwitchesResult turnOffSwitches(int n) {
    SwitchesResult result;
    // TODO(Student 3): Decrease and Conquer algorithm. Use `n`, fill `result`. No cin/cout here.
    return result;
}

// ===== Result -> text =====
std::string formatSwitchesResult(const SwitchesResult& result) {
    return "minMoves = " + std::to_string(result.minMoves) +
           ", toggles = [" + utils::joinInts(result.toggles) + "]";
}

// ===== Custom input =====
void runTask3CustomInput() {
    utils::printBanner("SECURITY SWITCHES - CUSTOM INPUT");

    // 20 is only a practical limit (the number of moves grows very fast).
    int n = utils::readIntInRange("Enter the number of switches n (1..20): ", 1, 20);

    SwitchesResult result = turnOffSwitches(n);
    std::cout << "\nResult: " << formatSwitchesResult(result) << '\n';
}

// ===== Task menu =====
void runTask3() {
    utils::runTaskMenu("SECURITY SWITCHES", runTask3CustomInput, runTask3Tests);
}
