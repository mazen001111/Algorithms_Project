#include "task4_point_coloring.h"

#include <iostream>
#include <limits>
#include <set>
#include <utility>

#include "utils/console_utils.h"

// ----- Core algorithm --------------------------------------------------------

PointColoringResult colorPoints(const std::vector<Point>& points) {
    // TODO(Student 4): Implement the Iterative Improvement algorithm.
    //   - Use only `points`; never read from std::cin or print here.
    //   - Fill result.colors so that colors[i] ('B' or 'W') is the color of points[i].
    (void)points;  // Remove this line once `points` is used.

    PointColoringResult result;
    return result;
}

// ----- Output formatting -----------------------------------------------------

std::string formatPointColoringResult(const PointColoringResult& result) {
    std::string text = "colors = [";
    for (std::size_t i = 0; i < result.colors.size(); ++i) {
        if (i > 0) {
            text += ", ";
        }
        text += result.colors[i];
    }
    return text + "]";
}

// ----- Custom input ----------------------------------------------------------

void runTask4CustomInput() {
    utils::printBanner("POINT COLORING - CUSTOM INPUT");

    const int maxInt = std::numeric_limits<int>::max();
    const int minInt = std::numeric_limits<int>::min();

    const int n = utils::readIntInRange("Enter the number of points n (>= 1): ", 1, maxInt);

    std::vector<Point> points;
    std::set<std::pair<int, int>> seen;  // the specification requires distinct points
    while (static_cast<int>(points.size()) < n) {
        const std::vector<int> values = utils::readIntsOnLine(
            "Point " + std::to_string(points.size() + 1) + " as \"x y\": ", 2, minInt, maxInt);

        if (!seen.insert({values[0], values[1]}).second) {
            std::cout << "Points must be distinct. This point was already entered.\n";
            continue;
        }
        points.push_back(Point{values[0], values[1]});
    }

    const PointColoringResult result = colorPoints(points);
    std::cout << "\nResult: " << formatPointColoringResult(result) << '\n';
}

// ----- Task submenu ----------------------------------------------------------

void runTask4() {
    utils::runTaskMenu("POINT COLORING", runTask4CustomInput, runTask4Tests);
}
