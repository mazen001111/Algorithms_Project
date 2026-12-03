#include "utils/console_utils.h"

#include <cstdlib>
#include <iostream>
#include <sstream>

namespace utils {

namespace {

constexpr int kLineWidth = 40;

// Tries to parse the whole string as one integer (surrounding spaces allowed).
bool parseInt(const std::string& text, long long& value) {
    std::istringstream stream(text);
    if (!(stream >> value)) {
        return false;
    }
    std::string rest;
    return !(stream >> rest);  // nothing else may follow the number
}

}  // namespace

void printBanner(const std::string& title) {
    const std::string line(kLineWidth, '=');
    const int padding = (kLineWidth - static_cast<int>(title.size())) / 2;

    std::cout << '\n' << line << '\n';
    std::cout << std::string(padding > 0 ? padding : 0, ' ') << title << '\n';
    std::cout << line << "\n\n";
}

void printSeparator(char symbol) {
    std::cout << std::string(kLineWidth, symbol) << '\n';
}

std::string joinInts(const std::vector<int>& values) {
    std::string text;
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i > 0) {
            text += ", ";
        }
        text += std::to_string(values[i]);
    }
    return text;
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt << std::flush;
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cout << "\nInput stream closed. Exiting.\n";
        std::exit(0);
    }
    if (!line.empty() && line.back() == '\r') {  // tolerate Windows line endings
        line.pop_back();
    }
    return line;
}

int readIntInRange(const std::string& prompt, int minValue, int maxValue) {
    while (true) {
        long long value = 0;
        if (parseInt(readLine(prompt), value) && value >= minValue && value <= maxValue) {
            return static_cast<int>(value);
        }
        std::cout << "Invalid input. Please enter an integer between "
                  << minValue << " and " << maxValue << ".\n";
    }
}

std::vector<int> readIntsOnLine(const std::string& prompt, int count,
                                int minValue, int maxValue) {
    while (true) {
        std::istringstream stream(readLine(prompt));
        std::vector<int> values;
        long long value = 0;
        bool valid = true;

        while (stream >> value) {
            if (value < minValue || value > maxValue) {
                valid = false;
                break;
            }
            values.push_back(static_cast<int>(value));
        }
        // Reject non-numeric leftovers (stream failed before reaching the end).
        if (valid && !stream.eof()) {
            valid = false;
        }
        if (valid && static_cast<int>(values.size()) == count) {
            return values;
        }
        std::cout << "Invalid input. Please enter exactly " << count
                  << " integer(s) between " << minValue << " and " << maxValue
                  << ", separated by spaces.\n";
    }
}

void waitForEnter() {
    readLine("\nPress Enter to continue...");
}

void runTaskMenu(const std::string& title, TaskAction customInput, TaskAction runTests) {
    bool inTaskMenu = true;

    while (inTaskMenu) {
        printBanner(title);
        std::cout << "1. Enter Custom Input\n"
                  << "2. Run All Test Cases\n"
                  << "\n"
                  << "0. Back to Main Menu\n"
                  << "\n";

        const int choice = readIntInRange("Choose an option: ", 0, 2);

        switch (choice) {
            case 1:
                customInput();
                waitForEnter();
                break;
            case 2:
                runTests();
                waitForEnter();
                break;
            case 0:
                inTaskMenu = false;
                break;
            default:
                // Unreachable: readIntInRange only returns 0..2.
                break;
        }
    }
}

}  // namespace utils
