// Task 4 - Point Coloring
// Required technique: Iterative Improvement
// Official function:  colorPoints(n: int, points: (x, y)[]) -> colors: char[]
// Owner: Student 4 (see README.md)
//
// Problem constraints (from the specification):
//   - n distinct points on the plane.
//   - On every horizontal or vertical line containing points, the number of
//     black and white points must be equal or differ by one.
//
// Representation decisions:
//   - Points use integer coordinates (grid intersections, as in the statement figure).
//   - n is points.size(), so it is not passed separately.
//   - colors[i] is the color of points[i]: 'B' (black) or 'W' (white).
#pragma once

#include <string>
#include <vector>

constexpr char kColorBlack = 'B';
constexpr char kColorWhite = 'W';

struct Point {
    int x = 0;
    int y = 0;
};

struct PointColoringResult {
    std::vector<char> colors;
};

// Core algorithm (Iterative Improvement). No console input/output allowed inside.
PointColoringResult colorPoints(const std::vector<Point>& points);

// Output formatting helper, shared by custom input and tests.
std::string formatPointColoringResult(const PointColoringResult& result);

// Custom input mode.
void runTask4CustomInput();

// Automated testing mode (defined in tests/task4_tests.cpp).
void runTask4Tests();

// Task submenu.
void runTask4();
