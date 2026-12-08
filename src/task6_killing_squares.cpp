#include "task6_killing_squares.h"

#include <algorithm>
#include <bitset>
#include <cstdint>
#include <iostream>
#include <unordered_map>

#include "utils/console_utils.h"

// ===== The algorithm (Ahmed Waleed Hussien) =====
//
// Dynamic Programming over the toothpicks (a "broken profile" DP, like the DP used for tiling
// problems), with a table of answers to smaller boards used as lower bounds.
//
// Order. The toothpicks are decided one by one, top to bottom:
//   horizontal line 0 (left to right), vertical toothpicks of row 0 (left to right),
//   horizontal line 1, vertical toothpicks of row 1, ..., horizontal line n.
// For each toothpick there are two choices: keep it or remove it (cost 1).
//
// State (what the rest of the board needs to know about the decisions made so far).
//   A square of side k is described by its two vertical sides: columns a and b = a + k.
//   Its boundary is intact when its top segment (line r, columns a..b), its bottom segment
//   (line r + k) and its two sides (columns a and b, rows r..r + k - 1) are all kept.
//   The state stores one bit per "open square": the top segment on line r is kept and the two
//   sides are kept from line r down to the current line. Only the last k lines can hold an
//   open square of side k, so line r is stored in slot r mod k and a pair (a, b) needs k bits.
//   While a horizontal line is being decided, the state also stores runStart: the first column
//   of the current run of kept toothpicks on that line.
//
// Transitions.
//   - Remove a vertical toothpick in column c: every open square with a side in column c is
//     broken, so its bit is cleared.
//   - Horizontal toothpick j on line t (columns j..j+1) completes the segments (a, j+1) of this
//     line. A segment is intact when it lies inside the current run of kept toothpicks.
//       * intact segment + open square of side k whose top is on line t - k  ->  the square is
//         complete and intact: this choice is forbidden;
//       * intact segment -> it becomes the top of a new open square (if it fits on the board);
//       * broken segment -> nothing can start or close here; the old bit is cleared.
//
// DP table. table[step][state] = the minimum number of toothpicks removed among the first `step`
// toothpicks over all choices that lead to `state` without an intact square. Different choices
// that lead to the same state are merged and only the cheapest one is kept: this is where the
// overlapping subproblems are shared. The answer is the cheapest state after the last toothpick;
// parent links stored with every entry give back the removed toothpicks.
//
// Bounds (smaller subproblems reused). best[m] = the answer for a board of m rows and n columns.
// It is computed for m = 1, 2, ..., n with the same DP, and the smaller answers are reused:
//   - while row t is being decided, the rows t+1..m-1 below form an untouched (m-1-t) x n board,
//     so at least best[m-1-t] more toothpicks must be removed. A partial choice with
//     cost + best[m-1-t] > limit is discarded;
//   - two boards separated by one row share no toothpick, so best[m] >= best[a] + best[m-1-a].
//     The search starts with the largest such value as the limit and raises the limit by one
//     until a solution exists. The first limit that works is the minimum.

namespace {

constexpr int kMaxBits = 256;  // enough for n <= 10 (n = 10 needs 220 bits)

struct ProfileState {
    bitset<kMaxBits> openSquares;
    int runStart = 0;

    bool operator==(const ProfileState& other) const {
        return runStart == other.runStart && openSquares == other.openSquares;
    }
};

struct ProfileStateHash {
    size_t operator()(const ProfileState& state) const {
        return hash<bitset<kMaxBits>>()(state.openSquares) * 31 + state.runStart;
    }
};

// One entry of the DP table: the cheapest way found to reach a state.
struct TableEntry {
    ProfileState state;
    int removed;
};

// Board of `rows` rows and `cols` columns of unit squares (squares larger than `rows` don't fit).
class SquareKiller {
public:
    SquareKiller(int rows, int cols) : rows_(rows), cols_(cols), firstBit_(cols + 1, vector<int>(cols + 1, -1)) {
        int bits = 0;
        for (int a = 0; a < cols; a++) {
            for (int b = a + 1; b <= cols && b - a <= rows; b++) {
                firstBit_[a][b] = bits;
                bits += b - a;  // one bit per line r mod k
            }
        }
    }

    // Runs the DP. Choices whose cost plus the lower bound for the untouched rows exceeds
    // `limit` are discarded. Returns the minimum, or -1 if every solution needs more than
    // `limit` toothpicks. If `removedToothpicks` is not null, it receives one optimal set.
    int solve(int limit, const vector<int>& lowerBoundForRows, vector<Toothpick>* removedToothpicks) {
        vector<TableEntry> layer{{ProfileState(), 0}};
        vector<vector<uint32_t>> parents;  // parents[step][i] = (index in previous layer << 1) | removed
        vector<Toothpick> order;           // the toothpick decided at each step

        for (int t = 0; t <= rows_; t++) {
            int rowsBelow = rows_ - 1 - t;
            int lowerBound = rowsBelow > 0 ? lowerBoundForRows[rowsBelow] : 0;

            for (int j = 0; j < cols_; j++) {
                order.push_back({t, j, true});
                layer = nextLayer(layer, limit, lowerBound, parents,
                                  [&](ProfileState& s, bool remove) { return decideHorizontal(s, t, j, remove); });
                if (layer.empty()) return -1;
            }
            if (t == rows_) break;
            for (int c = 0; c <= cols_; c++) {
                order.push_back({t, c, false});
                layer = nextLayer(layer, limit, lowerBound, parents,
                                  [&](ProfileState& s, bool remove) { return decideVertical(s, c, remove); });
            }
        }

        // The cheapest final state (the first one on ties, so the answer is deterministic).
        size_t best = 0;
        for (size_t i = 1; i < layer.size(); i++) {
            if (layer[i].removed < layer[best].removed) best = i;
        }

        if (removedToothpicks != nullptr) {
            removedToothpicks->clear();
            uint32_t index = static_cast<uint32_t>(best);
            for (size_t step = parents.size(); step-- > 0;) {
                uint32_t link = parents[step][index];
                if (link & 1u) removedToothpicks->push_back(order[step]);
                index = link >> 1;
            }
            reverse(removedToothpicks->begin(), removedToothpicks->end());
        }
        return layer[best].removed;
    }

private:
    int rows_;
    int cols_;
    vector<vector<int>> firstBit_;  // firstBit_[a][b] = first bit of the pair of columns (a, b)

    // Builds the next row of the DP table from the current one.
    template <typename Decide>
    vector<TableEntry> nextLayer(const vector<TableEntry>& layer, int limit, int lowerBound,
                                 vector<vector<uint32_t>>& parents, Decide decide) {
        vector<TableEntry> next;
        vector<uint32_t> links;
        unordered_map<ProfileState, size_t, ProfileStateHash> position;

        for (size_t i = 0; i < layer.size(); i++) {
            for (int remove = 0; remove <= 1; remove++) {
                int removed = layer[i].removed + remove;
                if (removed + lowerBound > limit) continue;  // can't finish within the limit

                ProfileState state = layer[i].state;
                if (!decide(state, remove == 1)) continue;  // this choice leaves a square intact

                uint32_t link = (static_cast<uint32_t>(i) << 1) | static_cast<uint32_t>(remove);
                auto found = position.find(state);
                if (found == position.end()) {
                    position.emplace(state, next.size());
                    next.push_back({state, removed});
                    links.push_back(link);
                } else if (removed < next[found->second].removed) {  // keep the cheaper way
                    next[found->second].removed = removed;
                    links[found->second] = link;
                }
            }
        }
        parents.push_back(move(links));
        return next;
    }

    // Horizontal toothpick j on line t. Returns false if the choice completes an intact square.
    bool decideHorizontal(ProfileState& s, int t, int j, bool remove) const {
        if (j == 0) s.runStart = 0;
        if (remove) s.runStart = j + 1;

        int b = j + 1;  // segments (a, b) of this line end at this toothpick
        for (int a = max(0, b - rows_); a < b; a++) {
            int side = b - a;
            int bit = firstBit_[a][b] + t % side;  // line t - side and line t share this slot
            if (a >= s.runStart) {                 // segment (a, b) on line t is intact
                if (s.openSquares[bit]) return false;  // bottom of an open square: intact square
                s.openSquares[bit] = (t + side <= rows_);  // top of a new open square
            } else {
                s.openSquares[bit] = false;  // broken segment: no square starts or ends here
            }
        }
        return true;
    }

    // Vertical toothpick in column c (of the current row). Removing it breaks every open
    // square with a side in column c.
    bool decideVertical(ProfileState& s, int c, bool remove) const {
        s.runStart = 0;
        if (!remove) return true;
        for (int a = max(0, c - rows_); a < c; a++) {
            for (int slot = 0; slot < c - a; slot++) s.openSquares[firstBit_[a][c] + slot] = false;
        }
        for (int b = c + 1; b <= cols_ && b - c <= rows_; b++) {
            for (int slot = 0; slot < b - c; slot++) s.openSquares[firstBit_[c][b] + slot] = false;
        }
        return true;
    }
};

}  // namespace

vector<Toothpick> breakAllSquares(int n) {
    vector<Toothpick> removedToothpicks;
    if (n < 1 || n > kMaxBoardSize) return removedToothpicks;

    // best[m] = minimum for a board of m rows and n columns, for m = 0, 1, ..., n.
    vector<int> best(n + 1, 0);
    for (int m = 1; m <= n; m++) {
        int limit = best[m - 1];
        for (int a = 0; a <= m - 1; a++) limit = max(limit, best[a] + best[m - 1 - a]);

        SquareKiller board(m, n);
        vector<Toothpick>* output = (m == n) ? &removedToothpicks : nullptr;
        int answer;
        while ((answer = board.solve(limit, best, output)) < 0) limit++;
        best[m] = answer;
    }
    return removedToothpicks;
}

// ===== Result -> text =====
string formatToothpicks(const vector<Toothpick>& removedToothpicks) {
    string text = "removed = " + to_string(removedToothpicks.size()) + ", toothpicks = [";
    for (size_t i = 0; i < removedToothpicks.size(); i++) {
        const Toothpick& t = removedToothpicks[i];
        if (i > 0) text += ", ";
        text += (t.horizontal ? "H(" : "V(") + to_string(t.row) + "," + to_string(t.col) + ")";
    }
    return text + "]";
}

// ===== Board drawing (for the console) =====
// '+' = corner, "---" / '|' = toothpick still on the board, blank = removed toothpick.
string drawBoard(int n, const vector<Toothpick>& removedToothpicks) {
    vector<vector<bool>> horizontal(n + 1, vector<bool>(n, true));
    vector<vector<bool>> vertical(n, vector<bool>(n + 1, true));
    for (const Toothpick& t : removedToothpicks) {
        if (t.horizontal) horizontal[t.row][t.col] = false;
        else vertical[t.row][t.col] = false;
    }

    string text;
    for (int r = 0; r <= n; r++) {
        for (int c = 0; c < n; c++) text += string("+") + (horizontal[r][c] ? "---" : "   ");
        text += "+\n";
        if (r == n) break;
        for (int c = 0; c <= n; c++) {
            text += vertical[r][c] ? '|' : ' ';
            if (c < n) text += "   ";
        }
        text += '\n';
    }
    return text;
}

// ===== Custom input =====
void runTask6CustomInput() {
    utils::printBanner("KILLING SQUARES - CUSTOM INPUT");

    // n <= 7 is a practical limit: the number of DP states grows quickly with n.
    int n = utils::readIntInRange("Enter the board size n (1.." + to_string(kMaxConsoleBoardSize) + "): ",
                                  1, kMaxConsoleBoardSize);

    vector<Toothpick> removedToothpicks = breakAllSquares(n);
    cout << "\nResult: " << formatToothpicks(removedToothpicks) << '\n'
         << "(H(r,c) = horizontal toothpick on line r, column c; "
         << "V(r,c) = vertical toothpick in row r, line c)\n"
         << "\nBoard after removing the toothpicks:\n"
         << drawBoard(n, removedToothpicks);
}

// ===== Task menu =====
void runTask6() {
    utils::runTaskMenu("KILLING SQUARES", runTask6CustomInput, runTask6Tests);
}
