// Task 4 - Point Coloring | Technique: Iterative Improvement | Owner: Omar Saeed Ellithy
// Official: colorPoints(n: int, points: (x, y)[]) -> colors: char[]
//   points: n distinct integer (x, y)
//   colors[i] is 'B' (black) or 'W' (white) for points[i]
#pragma once

#include <string>
#include <vector>

struct Point {
    int x = 0;
    int y = 0;
};

std::vector<char> colorPoints(int n, const std::vector<Point>& points);  // the algorithm
std::string formatColors(const std::vector<char>& colors);              // result -> text

void runTask4CustomInput();
void runTask4Tests();  // in tests/task4_tests.cpp
void runTask4();       // task menu
