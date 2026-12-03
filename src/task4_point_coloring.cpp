#include "task4_point_coloring.h"

#include <iostream>

#include "utils/console_utils.h"

// ===== The algorithm (Student 4) =====
PointColoringResult colorPoints(const std::vector<Point>& points) {
    PointColoringResult result;
    // TODO(Student 4): Iterative Improvement algorithm. Use `points`, fill `result`. No cin/cout here.
    return result;
}

// ===== Result -> text =====
std::string formatPointColoringResult(const PointColoringResult& result) {
    std::string text = "colors = [";
    for (size_t i = 0; i < result.colors.size(); i++) {
        if (i > 0) text += ", ";
        text += result.colors[i];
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

    PointColoringResult result = colorPoints(points);
    std::cout << "\nResult: " << formatPointColoringResult(result) << '\n';
}

// ===== Task menu =====
void runTask4() {
    utils::runTaskMenu("POINT COLORING", runTask4CustomInput, runTask4Tests);
}
