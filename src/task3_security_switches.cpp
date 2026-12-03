#include "task3_security_switches.h"

#include <iostream>

#include "utils/console_utils.h"

// ----- Core algorithm --------------------------------------------------------

SwitchesResult turnOffSwitches(int n) {
    // TODO(Student 3): Implement the Decrease and Conquer algorithm.
    //   - Use only `n`; never read from std::cin or print here.
    //   - Fill result.minMoves and result.toggles (zero-based switch indices).
    (void)n;  // Remove this line once `n` is used.

    SwitchesResult result;
    return result;
}

// ----- Output formatting -----------------------------------------------------

std::string formatSwitchesResult(const SwitchesResult& result) {
    return "minMoves = " + std::to_string(result.minMoves) +
           ", toggles = [" + utils::joinInts(result.toggles) + "]";
}

// ----- Custom input ----------------------------------------------------------

void runTask3CustomInput() {
    utils::printBanner("SECURITY SWITCHES - CUSTOM INPUT");

    const int n = utils::readIntInRange(
        "Enter the number of switches n (" + std::to_string(kMinSwitches) + ".." +
            std::to_string(kMaxSwitches) + "): ",
        kMinSwitches, kMaxSwitches);

    const SwitchesResult result = turnOffSwitches(n);
    std::cout << "\nResult: " << formatSwitchesResult(result) << '\n';
}

// ----- Task submenu ----------------------------------------------------------

void runTask3() {
    utils::runTaskMenu("SECURITY SWITCHES", runTask3CustomInput, runTask3Tests);
}
