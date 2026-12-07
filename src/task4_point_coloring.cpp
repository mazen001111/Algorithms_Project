#include "task4_point_coloring.h"

#include <algorithm>
#include <iostream>

#include "utils/console_utils.h"

// ===== The algorithm (Student 4) =====
// Iterative Improvement.
//
// 1. Pairing. On every horizontal line, sort its points by x and join them in pairs:
//    1st-2nd, 3rd-4th, ... (an odd line leaves its last point unpaired). Do the same on
//    every vertical line, sorted by y. Each point now has at most one horizontal partner
//    and at most one vertical partner.
// 2. Goal. If every pair gets two different colours, each line is made of B/W pairs plus
//    at most one extra point, so its two colour counts differ by at most one.
// 3. Start from a complete (but bad) colouring: every point is 'B'.
//    Objective = number of "bad" pairs (both points the same colour).
// 4. Improvement step on a bad pair (u, v): flip v. If that makes v's other pair bad,
//    flip the next point too, and so on along the chain, stopping as soon as a pair that
//    was bad becomes good or the chain ends. Every step lowers the objective by 1 or 2 and
//    never turns a good pair bad, so the loop stops with 0 bad pairs = a valid colouring.

// Sorts one line's points (by x on a row, by y on a column) and pairs 1st-2nd, 3rd-4th, ...
static void pairUp(vector<int> &group, const vector<Point> &points, bool byX, vector<int> &partner)
{
    sort(group.begin(), group.end(), [&](int a, int b)
         { return byX ? points[a].x < points[b].x : points[a].y < points[b].y; });
    for (size_t i = 0; i + 1 < group.size(); i += 2)
    {
        partner[group[i]] = group[i + 1];
        partner[group[i + 1]] = group[i];
    }
}

// Builds the pairs of every line. byRow = true: horizontal lines (same y), paired along x.
static vector<int> buildPairs(int n, const vector<Point> &points, bool byRow)
{
    vector<int> partner(n, -1);
    vector<int> order(n);
    for (int i = 0; i < n; i++)
        order[i] = i;
    // Group the points line by line (same y for rows, same x for columns).
    sort(order.begin(), order.end(), [&](int a, int b)
         { return byRow ? points[a].y < points[b].y : points[a].x < points[b].x; });
    size_t start = 0;
    while (start < order.size())
    {
        size_t end = start;
        vector<int> group;
        while (end < order.size() &&
               (byRow ? points[order[end]].y == points[order[start]].y
                      : points[order[end]].x == points[order[start]].x))
        {
            group.push_back(order[end]);
            end++;
        }
        pairUp(group, points, byRow, partner);
        start = end;
    }
    return partner;
}

// One improvement step on the bad pair (u, v), walking forward through v.
static void improve(int u, int v, const vector<int> &rowMate, const vector<int> &colMate,
                    vector<char> &colors)
{
    int prev = u, cur = v;
    while (true)
    {
        colors[cur] = (colors[cur] == 'B') ? 'W' : 'B'; // flip: pair (prev, cur) is now good
        // The other pair of `cur` (the one not leading back to prev).
        int next = (rowMate[cur] == prev) ? colMate[cur] : rowMate[cur];
        if (next == -1 || next == u)
            return; // chain ended
        if (colors[next] != colors[cur])
            return; // it was bad and is now good: stop
        prev = cur; // it was good and became bad:
        cur = next; // flip the next point as well
    }
}

vector<char> colorPoints(int n, const vector<Point> &points)
{
    vector<char> colors(n, 'B'); // initial colouring: all black
    if (n == 0)
        return colors;

    vector<int> rowMate = buildPairs(n, points, true);  // partner on the same horizontal line
    vector<int> colMate = buildPairs(n, points, false); // partner on the same vertical line

    // Visit every chain of pairs from one end (or anywhere, for a closed loop) and fix each
    // bad pair as it is reached. Because a step never makes a good pair bad, one pass is enough.
    vector<bool> visited(n, false);
    auto walkChain = [&](int start)
    {
        int prev = -1, cur = start;
        visited[cur] = true;
        while (true)
        {
            int next;
            if (prev == -1)
                next = (rowMate[cur] != -1) ? rowMate[cur] : colMate[cur];
            else
                next = (rowMate[cur] == prev) ? colMate[cur] : rowMate[cur];
            if (next == -1)
                break; // end of an open chain
            if (colors[next] == colors[cur])
                improve(cur, next, rowMate, colMate, colors);
            if (visited[next])
                break; // closed loop is done
            visited[next] = true;
            prev = cur;
            cur = next;
        }
    };
    // Open chains first, starting from an end (a point with fewer than two partners) ...
    for (int i = 0; i < n; i++)
    {
        if (!visited[i] && (rowMate[i] == -1 || colMate[i] == -1))
            walkChain(i);
    }
    // ... then the closed loops (every point has both partners).
    for (int i = 0; i < n; i++)
    {
        if (!visited[i])
            walkChain(i);
    }
    return colors;
}

// ===== Result -> text =====
string formatColors(const vector<char> &colors)
{
    string text = "colors = [";
    for (size_t i = 0; i < colors.size(); i++)
    {
        if (i > 0)
            text += ", ";
        text += colors[i];
    }
    return text + "]";
}

// ===== Custom input =====
void runTask4CustomInput()
{
    utils::printBanner("POINT COLORING - CUSTOM INPUT");

    int n = utils::readIntInRange("Enter the number of points n (1..100000): ", 1, 100000);

    vector<Point> points;
    while ((int)points.size() < n)
    {
        string prompt = "Point " + to_string(points.size() + 1) + " as \"x y\": ";
        vector<int> xy = utils::readIntsOnLine(prompt, 2, -1000000000, 1000000000);

        bool duplicate = false;
        for (const Point &p : points)
        {
            if (p.x == xy[0] && p.y == xy[1])
                duplicate = true;
        }
        if (duplicate)
        {
            cout << "Points must be distinct. This point was already entered.\n";
        }
        else
        {
            points.push_back({xy[0], xy[1]});
        }
    }

    vector<char> colors = colorPoints(n, points);
    cout << "\nResult: " << formatColors(colors) << '\n';
}

// ===== Task menu =====
void runTask4()
{
    utils::runTaskMenu("POINT COLORING", runTask4CustomInput, runTask4Tests);
}