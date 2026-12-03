// Task 4 - Point Coloring | Technique: Iterative Improvement | Owner: Student 4
// Official: colorPoints(n, points) -> colors
//   points: distinct integer (x, y)  (n = points.size())
//   colors[i] is 'B' (black) or 'W' (white) for points[i]
#pragma once

#include <string>
#include <vector>

struct Point {
    int x = 0;
    int y = 0;
};

struct PointColoringResult {
    std::vector<char> colors;
};

PointColoringResult colorPoints(const std::vector<Point>& points);         // the algorithm
std::string formatPointColoringResult(const PointColoringResult& result);  // result -> text

void runTask4CustomInput();
void runTask4Tests();  // in tests/task4_tests.cpp
void runTask4();       // task menu
