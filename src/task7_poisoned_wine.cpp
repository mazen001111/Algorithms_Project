#include "task7_poisoned_wine.h"

#include <iostream>

#include "utils/console_utils.h"

// ===== The algorithm (Mohamed Ismail Mohamed) =====
//
// Key observation: a tester gives more than "dead / alive". Death comes exactly 30 days after
// the poison is tasted, so if a tester tastes on several days, the day he dies tells us WHICH
// day's barrels had the poison. With D tasting days a tester has D + 1 possible results:
//   alive -> group 0,  dies on day 30 -> group 1,  dies on day 31 -> group 2, ...
//
// Divide and Conquer (like binary search, but splitting into D + 1 parts instead of 2):
//   assign(barrels lo..hi-1, tester t):
//     one barrel left (or no testers left) -> stop.
//     otherwise -> divide the barrels into D + 1 equal groups (in order). Tester t does not
//                  taste group 0, and tastes group k (k >= 1) on day k - 1. Then conquer every
//                  group with the next tester t + 1 (he is shared by all groups of this level).
//
//   decoder, find(barrels lo..hi-1, tester t): tester t's death day says which group has the
//     poison. Keep only that group and continue with tester t + 1 until one barrel is left.
//
// How many days D: the smallest D with (D + 1)^testers >= 1000, so the answer is known as early
// as possible. The feast is on day 35, so a tester must die by day 34 and the last useful
// tasting day is 34 - 30 = 4 (days 0..4, D <= 5). No plan can tell more than 6^testers results
// apart, so a plan exists exactly when 6^testers >= 1000, i.e. testers >= 4.
//   10 testers -> D = 1 (2^10 = 1024): everybody tastes on day 0, plain binary splitting.
//    8 testers -> D = 2 (3^8 = 6561): days 0 and 1, splitting into 3 groups each time.
//
// Complexity (N = 1000 barrels, b = D + 1 groups, L = ceil(log_b N) levels):
//   T(N) = b T(N / b) + O(N) -> O(N log_b N) time to build the schedule, O(L) per decoding.
//   Space: O(N log_b N) for the schedule (each barrel is in at most L lists), O(L) recursion depth.

namespace {

const int LAST_TASTING_DAY = FEAST_DAY - 1 - DAYS_UNTIL_DEATH;  // day 4 -> death on day 34
const int MAX_TASTING_DAYS = LAST_TASTING_DAY + 1;              // days 0, 1, 2, 3, 4

// Size of each group when `size` barrels are split into `parts` groups (rounded up).
int groupSize(int size, int parts) {
    return (size + parts - 1) / parts;
}

// Divide the barrels lo..hi-1 into (days + 1) groups. Tester `tester` tastes group k on day k - 1,
// then each group is solved with the next tester. tastes[t][d] = barrels tester t tastes on day d.
void assignBarrels(int lo, int hi, int tester, int testers, int days,
                   vector<vector<vector<int>>>& tastes) {
    if (hi - lo <= 1 || tester == testers) return;  // base case: the barrel is already known

    int size = groupSize(hi - lo, days + 1);
    for (int k = 0; k <= days; k++) {
        int groupLo = lo + k * size;
        int groupHi = min(hi, groupLo + size);
        if (groupLo >= groupHi) break;  // fewer barrels than groups
        if (k >= 1) {
            for (int b = groupLo; b < groupHi; b++) tastes[tester][k - 1].push_back(b);
        }
        assignBarrels(groupLo, groupHi, tester + 1, testers, days, tastes);
    }
}

// Follows the death days down the same divisions and returns the poisoned barrel,
// or -1 if the death days could not happen with this plan.
int findBarrel(int lo, int hi, int tester, int days, const vector<int>& deathDays) {
    int testers = static_cast<int>(deathDays.size());
    if (hi - lo == 1) {
        // The testers that were not needed tasted nothing, so they must still be alive.
        for (int t = tester; t < testers; t++)
            if (deathDays[t] != -1) return -1;
        return lo;
    }
    if (tester == testers) return -1;

    int group = 0;  // alive -> group 0
    if (deathDays[tester] != -1) {
        group = deathDays[tester] - DAYS_UNTIL_DEATH + 1;  // tasted on day group - 1
        if (group < 1 || group > days) return -1;
    }
    int size = groupSize(hi - lo, days + 1);
    int groupLo = lo + group * size;
    int groupHi = min(hi, groupLo + size);
    if (groupLo >= groupHi) return -1;  // this group is empty
    return findBarrel(groupLo, groupHi, tester + 1, days, deathDays);
}

}  // namespace

WineTestPlan designWineTests(int testers) {
    WineTestPlan plan;
    if (testers < 1) return plan;

    // Smallest number of tasting days that gives at least 1000 different results.
    int days = 0;
    for (int d = 1; d <= MAX_TASTING_DAYS && days == 0; d++) {
        long long results = 1;
        for (int t = 0; t < testers && results < NUM_BARRELS; t++) results *= (d + 1);
        if (results >= NUM_BARRELS) days = d;
    }
    if (days == 0) return plan;  // not possible: even 5 tasting days are not enough

    vector<vector<vector<int>>> tastes(testers, vector<vector<int>>(days));
    assignBarrels(0, NUM_BARRELS, 0, testers, days, tastes);

    for (int t = 0; t < testers; t++) {
        for (int d = 0; d < days; d++) {
            if (tastes[t][d].empty()) continue;
            TastingAssignment entry;
            entry.tester = t;
            entry.day = d;
            entry.barrels = tastes[t][d];
            plan.schedule.push_back(entry);
        }
    }

    plan.possible = true;
    plan.decoder = [testers, days](const vector<int>& deathDays) {
        if (static_cast<int>(deathDays.size()) != testers) return -1;
        return findBarrel(0, NUM_BARRELS, 0, days, deathDays);
    };
    return plan;
}

// ===== Result -> text =====
string formatWineTestPlan(const WineTestPlan& plan) {
    return string("possible = ") + (plan.possible ? "true" : "false") +
           ", schedule entries = " + to_string(plan.schedule.size()) +
           ", decoder = " + (plan.decoder ? "provided" : "none");
}

// ===== Custom input =====
void runTask7CustomInput() {
    utils::printBanner("POISONED WINE - CUSTOM INPUT");

    cout << NUM_BARRELS << " barrels, death after " << DAYS_UNTIL_DEATH
         << " days, feast on day " << FEAST_DAY << ".\n";
    int testers = utils::readIntInRange("Enter the number of testers (1..1000): ", 1, 1000);

    WineTestPlan plan = designWineTests(testers);
    cout << "\nResult: " << formatWineTestPlan(plan) << '\n';
}

// ===== Task menu =====
void runTask7() {
    utils::runTaskMenu("POISONED WINE", runTask7CustomInput, runTask7Tests);
}
