#include "task7_poisoned_wine.h"

#include <iostream>

#include "utils/console_utils.h"

// ----- Core algorithm --------------------------------------------------------

WineTestPlan designWineTests(int testers) {
    // TODO(Student 7): Implement the Divide and Conquer algorithm.
    //   - Use only `testers` and the constants in the header; never read from
    //     std::cin or print here.
    //   - Set plan.possible; when possible, fill plan.schedule and plan.decoder.
    (void)testers;  // Remove this line once `testers` is used.

    WineTestPlan plan;
    return plan;
}

// ----- Output formatting -----------------------------------------------------

std::string formatWineTestPlan(const WineTestPlan& plan) {
    // Prints a compact summary; the full schedule can be long (up to 1,000 barrels).
    // TODO(Student 7): Extend this if you want to show the full schedule.
    return std::string("possible = ") + (plan.possible ? "true" : "false") +
           ", schedule entries = " + std::to_string(plan.schedule.size()) +
           ", decoder = " + (plan.decoder ? "provided" : "none");
}

// ----- Custom input ----------------------------------------------------------

void runTask7CustomInput() {
    utils::printBanner("POISONED WINE - CUSTOM INPUT");

    std::cout << "Barrels: " << kNumBarrels << ", death after " << kDaysUntilDeath
              << " days, feast on day " << kFeastDay << ".\n";

    const int testers = utils::readIntInRange(
        "Enter the number of testers (" + std::to_string(kMinTesters) + ".." +
            std::to_string(kMaxTesters) + "): ",
        kMinTesters, kMaxTesters);

    const WineTestPlan plan = designWineTests(testers);
    std::cout << "\nResult: " << formatWineTestPlan(plan) << '\n';

    // TODO(Student 7): Optionally let the user pick a poisoned barrel, simulate
    // which testers die and when, and show what plan.decoder returns.
}

// ----- Task submenu ----------------------------------------------------------

void runTask7() {
    utils::runTaskMenu("POISONED WINE", runTask7CustomInput, runTask7Tests);
}
