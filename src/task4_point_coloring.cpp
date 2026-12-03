#include "task4_point_coloring.h"

#include <iostream>

#include "utils/console_utils.h"

// ===== The algorithm (Student 4) =====
vector<char> colorPoints(int n, const vector<Point>& points) {
    vector<char> colors;
    // TODO(Student 4): Iterative Improvement algorithm. Use `n` and `points`, fill `colors`. No cin/cout here.
    return colors;
}

// ===== Result -> text =====
string formatColors(const vector<char>& colors) {
    string text = "colors = [";
    for (size_t i = 0; i < colors.size(); i++) {
        if (i > 0) text += ", ";
        text += colors[i];
    }
    return text + "]";
}

// ===== Custom input =====
void runTask4CustomInput() {
    utils::printBanner("POINT COLORING - CUSTOM INPUT");

    int n = utils::readIntInRange("Enter the number of points n (1..100000): ", 1, 100000);

    vector<Point> points;
    while ((int)points.size() < n) {
        string prompt = "Point " + to_string(points.size() + 1) + " as \"x y\": ";
        vector<int> xy = utils::readIntsOnLine(prompt, 2, -1000000000, 1000000000);

        bool duplicate = false;
        for (const Point& p : points) {
            if (p.x == xy[0] && p.y == xy[1]) duplicate = true;
        }
        if (duplicate) {
            cout << "Points must be distinct. This point was already entered.\n";
        } else {
            points.push_back({xy[0], xy[1]});
        }
    }

    vector<char> colors = colorPoints(n, points);
    cout << "\nResult: " << formatColors(colors) << '\n';
}

// ===== Task menu =====
void runTask4() {
    utils::runTaskMenu("POINT COLORING", runTask4CustomInput, runTask4Tests);
}
