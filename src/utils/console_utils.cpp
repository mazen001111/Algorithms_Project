#include "utils/console_utils.h"

#include <cstdlib>
#include <iostream>
#include <sstream>

namespace utils {

namespace {

constexpr int kLineWidth = 40;

// Tries to parse the whole string as one integer (surrounding spaces allowed).
bool parseInt(const string& text, long long& value) {
    istringstream stream(text);
    if (!(stream >> value)) {
        return false;
    }
    string rest;
    return !(stream >> rest);  // nothing else may follow the number
}

}  // namespace

void printBanner(const string& title) {
    const string line(kLineWidth, '=');
    const int padding = (kLineWidth - static_cast<int>(title.size())) / 2;

    cout << '\n' << line << '\n';
    cout << string(padding > 0 ? padding : 0, ' ') << title << '\n';
    cout << line << "\n\n";
}

void printSeparator(char symbol) {
    cout << string(kLineWidth, symbol) << '\n';
}

string joinInts(const vector<int>& values) {
    string text;
    for (size_t i = 0; i < values.size(); ++i) {
        if (i > 0) {
            text += ", ";
        }
        text += to_string(values[i]);
    }
    return text;
}

string readLine(const string& prompt) {
    cout << prompt << flush;
    string line;
    if (!getline(cin, line)) {
        cout << "\nInput stream closed. Exiting.\n";
        exit(0);
    }
    if (!line.empty() && line.back() == '\r') {  // tolerate Windows line endings
        line.pop_back();
    }
    return line;
}

int readIntInRange(const string& prompt, int minValue, int maxValue) {
    while (true) {
        long long value = 0;
        if (parseInt(readLine(prompt), value) && value >= minValue && value <= maxValue) {
            return static_cast<int>(value);
        }
        cout << "Invalid input. Please enter an integer between "
             << minValue << " and " << maxValue << ".\n";
    }
}

vector<int> readIntsOnLine(const string& prompt, int count,
                           int minValue, int maxValue) {
    while (true) {
        istringstream stream(readLine(prompt));
        vector<int> values;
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
        cout << "Invalid input. Please enter exactly " << count
             << " integer(s) between " << minValue << " and " << maxValue
             << ", separated by spaces.\n";
    }
}

void waitForEnter() {
    readLine("\nPress Enter to continue...");
}

void runTaskMenu(const string& title, TaskAction customInput, TaskAction runTests) {
    bool inTaskMenu = true;

    while (inTaskMenu) {
        printBanner(title);
        cout << "1. Enter Custom Input\n"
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
