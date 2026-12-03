// Automated tests for Task 5 - King Arthur's Round Table.
// Owner: Student 5.
//
// How to complete:
//   1. Replace the placeholder inputs with meaningful cases (at least three).
//   2. Fill `expected` ONLY with results you have verified by hand.
//      A test with expected == std::nullopt is reported as PENDING.
//   3. Many seatings can be valid, so consider replacing the exact comparison in
//      resultsMatch() with a checker (every knight seated once, all neighbours
//      friends, including the last and first seats).

#include <optional>
#include <string>
#include <vector>

#include "task5_round_table.h"
#include "utils/test_utils.h"

namespace {

struct RoundTableTestCase {
    std::string description;
    FriendshipMatrix friends;
    std::optional<SeatingResult> expected;  // std::nullopt => PENDING
};

// Builds an n x n matrix where everybody is friends with everybody.
FriendshipMatrix allFriends(int n) {
    FriendshipMatrix friends(n, std::vector<bool>(n, true));
    for (int i = 0; i < n; ++i) {
        friends[i][i] = false;
    }
    return friends;
}

std::vector<RoundTableTestCase> buildTestCases() {
    // Placeholder input: 6 knights where knight i and knight i+3 are enemies.
    FriendshipMatrix sixKnights = allFriends(6);
    for (int i = 0; i < 3; ++i) {
        sixKnights[i][i + 3] = false;
        sixKnights[i + 3][i] = false;
    }

    // TODO(Student 5): Add verified expected results.
    return {
        {"Placeholder: 3 knights, all friends", allFriends(3), std::nullopt},
        {"Placeholder: 4 knights, all friends", allFriends(4), std::nullopt},
        {"Placeholder: 6 knights, 3 pairs of enemies", sixKnights, std::nullopt},
    };
}

bool resultsMatch(const SeatingResult& expected, const SeatingResult& actual) {
    // TODO(Student 5): Replace with a seating validator if several answers are valid.
    return expected.seating == actual.seating;
}

std::string formatInput(const RoundTableTestCase& test) {
    std::string text = "n = " + std::to_string(test.friends.size()) + ", friends = [";
    for (std::size_t i = 0; i < test.friends.size(); ++i) {
        if (i > 0) {
            text += " / ";
        }
        for (bool isFriend : test.friends[i]) {
            text += isFriend ? '1' : '0';
        }
    }
    return text + "]";
}

}  // namespace

void runTask5Tests() {
    utils::printTestHeader("ROUND TABLE TESTS");
    utils::TestSummary summary;

    const std::vector<RoundTableTestCase> tests = buildTestCases();
    for (std::size_t i = 0; i < tests.size(); ++i) {
        const RoundTableTestCase& test = tests[i];
        const SeatingResult actual = seatKnights(test.friends);

        std::string expectedText = utils::kExpectedNotDefined;
        utils::TestStatus status = utils::TestStatus::Pending;
        if (test.expected) {
            expectedText = formatSeatingResult(*test.expected);
            status = utils::statusFrom(resultsMatch(*test.expected, actual));
        }

        utils::reportTestResult(summary, static_cast<int>(i + 1), test.description,
                                formatInput(test), expectedText,
                                formatSeatingResult(actual), status);
    }

    utils::printTestSummary(summary);
}
