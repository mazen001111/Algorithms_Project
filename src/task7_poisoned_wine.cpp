#include "task7_poisoned_wine.h"

#include <iostream>

#include "utils/console_utils.h"

// ===== The algorithm (Student 7) =====
WineTestPlan designWineTests(int testers) {
    WineTestPlan plan;
    // TODO(Student 7): Divide and Conquer algorithm. Use `testers`, fill `plan`. No cin/cout here.
    return plan;
}

// ===== Result -> text =====
std::string formatWineTestPlan(const WineTestPlan& plan) {
    return std::string("possible = ") + (plan.possible ? "true" : "false") +
           ", schedule entries = " + std::to_string(plan.schedule.size()) +
           ", decoder = " + (plan.decoder ? "provided" : "none");
}

// ===== Custom input =====
void runTask7CustomInput() {
    utils::printBanner("POISONED WINE - CUSTOM INPUT");

    std::cout << NUM_BARRELS << " barrels, death after " << DAYS_UNTIL_DEATH
              << " days, feast on day " << FEAST_DAY << ".\n";
    int testers = utils::readIntInRange("Enter the number of testers (1..1000): ", 1, 1000);

    WineTestPlan plan = designWineTests(testers);
    std::cout << "\nResult: " << formatWineTestPlan(plan) << '\n';
}

// ===== Task menu =====
void runTask7() {
    utils::runTaskMenu("POISONED WINE", runTask7CustomInput, runTask7Tests);
}
