// Task 4 - Point Coloring | Technique: Iterative Improvement | Owner: Omar Saeed Ellithy
// Official: colorPoints(n: int, points: (x, y)[]) -> colors: char[]
//   points: n distinct integer (x, y)
//   colors[i] is 'B' (black) or 'W' (white) for points[i]
#pragma once

#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Point {
    int x;
    int y;
};

vector<char> colorPoints(int n, const vector<Point>& points);  // the algorithm
string formatColors(const vector<char>& colors);              // result -> text

void runTask4CustomInput();
void runTask4Tests();  // in tests/task4_tests.cpp
void runTask4();       // task menu
