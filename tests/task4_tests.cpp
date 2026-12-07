// Tests for Task 4 - Point Coloring (Omar Saeed Ellithy)
// Tests 1-6 were traced by hand (pairing + improvement steps) and checked line by line:
// on every horizontal and vertical line the counts of B and W differ by at most one.
// Tests 7-8 are too large to write out, so the test checks every line of the output instead.

#include <map>
#include <set>

#include "task4_point_coloring.h"
#include "utils/test_utils.h"

// Checks a colouring against the problem's rule and returns it as text for checkTest.
static string checkColoring(const vector<Point> &points, const vector<char> &colors)
{
    bool valid = colors.size() == points.size();
    map<int, int> rowBalance, colBalance; // (#B - #W) on each horizontal / vertical line
    for (size_t i = 0; valid && i < points.size(); i++)
    {
        if (colors[i] != 'B' && colors[i] != 'W')
            valid = false;
        int d = (colors[i] == 'B') ? 1 : -1;
        rowBalance[points[i].y] += d;
        colBalance[points[i].x] += d;
    }
    for (const auto &line : rowBalance)
        if (line.second > 1 || line.second < -1)
            valid = false;
    for (const auto &line : colBalance)
        if (line.second > 1 || line.second < -1)
            valid = false;
    return string("valid = ") + (valid ? "true" : "false") + ", n = " + to_string(points.size());
}

void runTask4Tests()
{
    utils::printTestHeader("POINT COLORING TESTS");
    utils::TestSummary summary;

    // Test 1: edge case, a single point. Nothing to fix: all-black start is already valid.
    utils::checkTest(summary, 1, "points = (0,0)", "colors = [B]",
                     formatColors(colorPoints(1, {{0, 0}})));

    // Test 2: a unit square. The pairs form one closed loop 0-2-3-1-0 (even length),
    // fixed by two improvement steps (flip 2, flip 1). Every line gets one B and one W.
    utils::checkTest(summary, 2, "points = (0,0) (0,1) (1,0) (1,1)", "colors = [B, W, W, B]",
                     formatColors(colorPoints(4, {{0, 0}, {0, 1}, {1, 0}, {1, 1}})));

    // Test 3: five points on one horizontal line -> pairs (0,1) (2,3), point 4 left over.
    // Result 3 B and 2 W on the line, and 1 point on each vertical line.
    utils::checkTest(summary, 3, "points = (0,0) (1,0) (2,0) (3,0) (4,0)",
                     "colors = [B, W, B, W, B]",
                     formatColors(colorPoints(5, {{0, 0}, {1, 0}, {2, 0}, {3, 0}, {4, 0}})));

    // Test 4: a plus sign; the centre (2,2) lies on two long lines (worked example in report).
    // Row y=2: B W W B B (3 B, 2 W). Column x=2: B W W B B (3 B, 2 W).
    utils::checkTest(summary, 4,
                     "points = (2,0) (2,1) (2,2) (2,3) (2,4) (0,2) (1,2) (3,2) (4,2)",
                     "colors = [B, W, W, B, B, B, W, B, B]",
                     formatColors(colorPoints(9, {{2, 0}, {2, 1}, {2, 2}, {2, 3}, {2, 4}, {0, 2}, {1, 2}, {3, 2}, {4, 2}})));

    // Test 5: a full 3 x 3 grid, every line has an odd number (3) of points.
    utils::checkTest(summary, 5,
                     "points = 3 x 3 grid (0,0) (1,0) (2,0) (0,1) (1,1) (2,1) (0,2) (1,2) (2,2)",
                     "colors = [B, W, B, W, B, W, B, W, B]",
                     formatColors(colorPoints(9, {{0, 0}, {1, 0}, {2, 0}, {0, 1}, {1, 1}, {2, 1}, {0, 2}, {1, 2}, {2, 2}})));

    // Test 6: scattered points in no particular order, with negative coordinates.
    utils::checkTest(summary, 6,
                     "points = (5,1) (-3,1) (5,7) (0,1) (-3,7) (0,-4) (8,-4) (8,7)",
                     "colors = [B, W, W, B, B, W, B, W]",
                     formatColors(colorPoints(8, {{5, 1}, {-3, 1}, {5, 7}, {0, 1}, {-3, 7}, {0, -4}, {8, -4}, {8, 7}})));

    // Test 7: a 100 x 100 grid (10,000 points, 200 lines of 100 points), checked line by line.
    {
        vector<Point> grid;
        for (int x = 0; x < 100; x++)
            for (int y = 0; y < 100; y++)
                grid.push_back({x, y});
        utils::checkTest(summary, 7, "100 x 100 grid (n = 10000), checked line by line",
                         "valid = true, n = 10000",
                         checkColoring(grid, colorPoints((int)grid.size(), grid)));
    }

    // Test 8: 100,000 distinct pseudo-random points (the custom-input maximum),
    // coordinates in [-1000, 999], checked line by line.
    {
        vector<Point> pts;
        set<pair<int, int>> seen;
        unsigned int seed = 12345;
        while (pts.size() < 100000)
        {
            seed = seed * 1103515245u + 12345u;
            int x = (int)((seed >> 8) % 2000) - 1000;
            seed = seed * 1103515245u + 12345u;
            int y = (int)((seed >> 8) % 2000) - 1000;
            if (seen.insert({x, y}).second)
                pts.push_back({x, y});
        }
        utils::checkTest(summary, 8, "100000 random distinct points, checked line by line",
                         "valid = true, n = 100000",
                         checkColoring(pts, colorPoints((int)pts.size(), pts)));
    }

    utils::printTestSummary(summary);
}