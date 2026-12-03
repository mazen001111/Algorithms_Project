// EED461 Algorithms Project - application entry point.
//
// main() only handles navigation: it shows the main menu in a loop and calls the
// selected task's submenu (runTask1() .. runTask8()). All algorithms live in their
// own src/taskN_*.cpp files and all tests live in tests/taskN_tests.cpp.

#include <iostream>

#include "task1_coin_removal.h"
#include "task2_domino_tiling.h"
#include "task3_security_switches.h"
#include "task4_point_coloring.h"
#include "task5_round_table.h"
#include "task6_killing_squares.h"
#include "task7_poisoned_wine.h"
#include "task8_tromino_tiling.h"
#include "utils/console_utils.h"

namespace {

void printMainMenu() {
    utils::printBanner("EED461 ALGORITHMS PROJECT");
    std::cout << "1. Coin Removal\n"
              << "2. Domino Tiling\n"
              << "3. Security Switches\n"
              << "4. Point Coloring\n"
              << "5. King Arthur's Round Table\n"
              << "6. Killing Squares\n"
              << "7. Poisoned Wine\n"
              << "8. Colored Tromino Tiling\n"
              << "\n"
              << "0. Exit\n"
              << "\n";
}

}  // namespace

int main() {
    bool running = true;

    while (running) {
        printMainMenu();
        const int choice = utils::readIntInRange("Choose a task: ", 0, 8);

        switch (choice) {
            case 1:
                runTask1();
                break;
            case 2:
                runTask2();
                break;
            case 3:
                runTask3();
                break;
            case 4:
                runTask4();
                break;
            case 5:
                runTask5();
                break;
            case 6:
                runTask6();
                break;
            case 7:
                runTask7();
                break;
            case 8:
                runTask8();
                break;
            case 0:
                running = false;
                std::cout << "\nGoodbye!\n";
                break;
            default:
                // Unreachable: readIntInRange only returns 0..8.
                std::cout << "Invalid choice. Please try again.\n";
                break;
        }
    }

    return 0;
}
