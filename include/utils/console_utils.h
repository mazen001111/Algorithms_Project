// Shared console helpers: banners, validated input, and the task submenu.
//
// Every read function here is line-based and validates its input, so an invalid
// entry never leaves cin in a failed state and the program never gets stuck.
// If the input stream is closed (EOF), the program exits cleanly.
//
// Shared file - changes here affect all eight tasks. Coordinate with the team first.
#pragma once

#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace utils {

// ----- Output helpers -------------------------------------------------------

// Prints a 40-column "=====" banner with the title centred inside it.
void printBanner(const string& title);

// Prints a 40-column separator line made of the given symbol.
void printSeparator(char symbol = '-');

// Joins integers as "a, b, c".
string joinInts(const vector<int>& values);

// ----- Validated input ------------------------------------------------------

// Reads one full line (after printing the prompt). Exits cleanly on EOF.
string readLine(const string& prompt);

// Reads a single integer in [minValue, maxValue]. Re-prompts until valid.
int readIntInRange(const string& prompt, int minValue, int maxValue);

// Reads exactly `count` integers from one line, each in [minValue, maxValue].
// Re-prompts until valid.
vector<int> readIntsOnLine(const string& prompt, int count,
                           int minValue, int maxValue);

// Waits until the user presses Enter.
void waitForEnter();

// ----- Task submenu ---------------------------------------------------------

using TaskAction = void (*)();

// Shows the standard task submenu in a loop:
//   1. Enter Custom Input   -> customInput()
//   2. Run All Test Cases   -> runTests()
//   0. Back to Main Menu    -> returns to the caller
void runTaskMenu(const string& title, TaskAction customInput, TaskAction runTests);

}  // namespace utils
