#include "task4_point_coloring.h"

#include <iostream>

#include "utils/console_utils.h"

// ===== The algorithm (Student 4) =====
std::vector<char> colorPoints(int n, const std::vector<Point>& points) {
    std::vector<char> colors;
    // TODO(Student 4): Iterative Improvement algorithm. Use `n` and `points`, fill `colors`. No cin/cout here.
    return colors;
}

// ===== Result -> text =====
std::string formatColors(const std::vector<char>& colors) {
    std::string text = "colors = [";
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

    std::vector<Point> points;
    while ((int)points.size() < n) {
        std::string prompt = "Point " + std::to_string(points.size() + 1) + " as \"x y\": ";
        std::vector<int> xy = utils::readIntsOnLine(prompt, 2, -1000000000, 1000000000);

        bool duplicate = false;
        for (const Point& p : points) {
            if (p.x == xy[0] && p.y == xy[1]) duplicate = true;
        }
        if (duplicate) {
            std::cout << "Points must be distinct. This point was already entered.\n";
        } else {
            points.push_back({xy[0], xy[1]});
        }
    }

    std::vector<char> colors = colorPoints(n, points);
    std::cout << "\nResult: " << formatColors(colors) << '\n';
}

// ===== Task menu =====
void runTask4() {
    utils::runTaskMenu("POINT COLORING", runTask4CustomInput, runTask4Tests);
}
