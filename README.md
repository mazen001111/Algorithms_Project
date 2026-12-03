# EED461 Algorithms Project

**Course:** EED461 – Design and Analysis of Algorithms (2026/2027)
**University:** Ain Shams University, Faculty of Engineering – Computer Engineering and Software Systems Program

## Project description

A C++17 console application that solves eight algorithmic problems, each with the
algorithmic technique assigned in the official project requirements. From one main
menu, the user picks a task. Each task can then run on **custom input** typed by the
user, or run its **predefined test cases** automatically.

> **Status:** this is the initial framework. The menus, input validation, result
> types and test infrastructure are in place. The eight algorithms are still
> `TODO` stubs that return empty results, and every test case is marked
> **PENDING** until its owner adds a verified expected result.

## Tasks and required techniques

| # | Task | Required technique | Official function |
|---|------|--------------------|-------------------|
| 1 | Coin Removal | Greedy | `removeCoins(n, coins) -> (possible, flips)` |
| 2 | Domino Tiling | Brute Force | `tileDominoes(n, missing1, missing2) -> (possible, dominoes)` |
| 3 | Security Switches | Decrease and Conquer | `turnOffSwitches(n) -> (minMoves, toggles)` |
| 4 | Point Coloring | Iterative Improvement | `colorPoints(n, points) -> colors` |
| 5 | King Arthur's Round Table | Dynamic Programming | `seatKnights(n, friends) -> seating` |
| 6 | Killing Squares | Dynamic Programming | `breakAllSquares(n) -> removedToothpicks` |
| 7 | Poisoned Wine | Divide and Conquer | `designWineTests(testers) -> (possible, schedule, decoder)` |
| 8 | Colored Tromino Tiling | Divide and Conquer | `tileTromino(n, missingRow, missingCol) -> tiles` |

Every task must use its assigned technique, even when another approach would be
more natural (official requirement).

### C++ interfaces

Same parameters and return values as the official PDF. A result with several parts
(e.g. `possible` + `flips`) is a small struct; a single list is returned as a `std::vector`.

| # | C++ signature |
|---|---------------|
| 1 | `CoinRemovalResult removeCoins(int n, const std::vector<char>& coins)` |
| 2 | `DominoTilingResult tileDominoes(int n, BoardCell missing1, BoardCell missing2)` |
| 3 | `SwitchesResult turnOffSwitches(int n)` |
| 4 | `std::vector<char> colorPoints(int n, const std::vector<Point>& points)` |
| 5 | `std::vector<int> seatKnights(int n, const std::vector<std::vector<bool>>& friends)` |
| 6 | `std::vector<Toothpick> breakAllSquares(int n)` |
| 7 | `WineTestPlan designWineTests(int testers)` |
| 8 | `std::vector<Tromino> tileTromino(int n, int missingRow, int missingCol)` |

### Representation decisions

The full notes are at the top of each header in `include/`. In short:

- **Indices are zero-based** everywhere (rows, columns, coins, switches, knights, barrels, testers).
- **Task 1:** coins are `'H'` / `'T'`. `flips` is the removal sequence (original positions, in removal order).
- **Task 2:** a `Domino` holds the two `BoardCell`s it covers. Input is checked against the spec: `2 <= n <= 8`, and the two missing squares are different and of opposite colors.
- **Task 3:** switch `0` is the leftmost, `n-1` the rightmost. `toggles` lists the switch toggled at each move.
- **Task 4:** integer coordinates. `colors[i]` is `'B'` or `'W'` for `points[i]`. Input points must be distinct.
- **Task 5:** `friends` is an `n x n` `std::vector<std::vector<bool>>`. Input is checked: `n > 2`, symmetric, and each knight has at least `n/2` friends. `seating` is the circular order.
- **Task 6:** a toothpick is `(row, col, horizontal)`, because `(row, col)` alone cannot tell horizontal from vertical. See `include/task6_killing_squares.h` for the coordinate system.
- **Task 7:** barrels `0..999`, day 0 = today, feast on day 35. `schedule` is a list of "tester T tastes barrels B on day D". `decoder` maps each tester's death day (or `-1`) to the poisoned barrel.
- **Task 8:** a `Tromino` holds its three cells and a color `0..2`.
- **Practical input limits** that are *not* in the spec, there only to keep console output readable: Task 3 `n <= 20`, Task 6 `n <= 10`, Task 8 `n <= 6`. Each limit is a number in that task's custom-input function, so the owner can change it.

## Project structure

```
project/
├── src/
│   ├── main.cpp                      # Main menu (while loop + switch) – navigation only
│   ├── task1_coin_removal.cpp        # Algorithm stub, formatting, custom input, submenu
│   ├── task2_domino_tiling.cpp
│   ├── task3_security_switches.cpp
│   ├── task4_point_coloring.cpp
│   ├── task5_round_table.cpp
│   ├── task6_killing_squares.cpp
│   ├── task7_poisoned_wine.cpp
│   ├── task8_tromino_tiling.cpp
│   └── utils/
│       ├── console_utils.cpp         # Banners, validated input, shared task submenu
│       └── test_utils.cpp            # PASS/FAIL/PENDING reporting and summary
├── include/
│   ├── task1_coin_removal.h          # Result structs + function declarations
│   ├── ...                           # (one header per task)
│   ├── task8_tromino_tiling.h
│   └── utils/
│       ├── console_utils.h
│       └── test_utils.h
├── tests/
│   ├── task1_tests.cpp               # Test cases + runTask1Tests()
│   ├── ...                           # (one test file per task)
│   └── task8_tests.cpp
├── docs/                             # Report material and notes
├── CMakeLists.txt
├── README.md
└── .gitignore
```

Each task is split into four functions:

| Function | Location | Responsibility |
|----------|----------|----------------|
| Core algorithm (e.g. `removeCoins`) | `src/taskN_*.cpp` | Problem-solving logic only: takes parameters, returns a result struct. **No `cin`/`cout`.** |
| `runTaskNCustomInput()` | `src/taskN_*.cpp` | Reads and validates user input, calls the algorithm, prints the result |
| `runTaskNTests()` | `tests/taskN_tests.cpp` | Runs the predefined test cases and prints PASS / FAIL / PENDING plus a summary |
| `runTaskN()` | `src/taskN_*.cpp` | The task submenu (custom input / run tests / back) |

Each task also has a `format...Result()` helper. Custom input and the tests both use it to print results.

## Requirements

- A C++17 compiler: GCC 8+, Clang 7+, or MSVC 2019+
- CMake 3.15 or newer
- A build tool: Ninja, Make, or Visual Studio

## Build instructions

### Windows (MinGW-w64 / MSYS2 g++ with Ninja)

```powershell
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=g++
cmake --build build
```

### Windows (MinGW Makefiles)

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
```

### Windows (Visual Studio)

```powershell
cmake -S . -B build
cmake --build build --config Debug
```

### Linux / macOS

```bash
cmake -S . -B build
cmake --build build
```

> Don't have CMake or Ninja? `python -m pip install --user cmake ninja` installs both.
> You may then need to add Python's user `Scripts` folder to `PATH`.

## Run instructions

| Platform / generator | Command |
|----------------------|---------|
| Windows – Ninja / MinGW Makefiles | `.\build\algorithms_project.exe` |
| Windows – Visual Studio | `.\build\Debug\algorithms_project.exe` |
| Linux / macOS | `./build/algorithms_project` |

Navigation:

1. The main menu lists the eight tasks. Enter `1`–`8` to open one, or `0` to exit.
2. In a task submenu:
   - `1` – **Enter Custom Input**: type your own input (it is validated) and see the result.
   - `2` – **Run All Test Cases**: runs that task's predefined tests.
   - `0` – back to the main menu.

Invalid entries (letters, out-of-range numbers, wrong number of values) are rejected
with a message, and you are asked again.

## Testing instructions

Tests are ordinary C++ files compiled into the same executable, so no extra framework
is needed. To run them, open a task and choose **2. Run All Test Cases**. Each test prints:

```
Running Test 1...
Input:    ...
Expected: ...
Actual:   ...
Status:   PASS | FAIL | PENDING
```

followed by a summary (Total / Passed / Failed / Pending).

**To add or complete a test** (task owners), edit `tests/taskN_tests.cpp`. Each test is one call:

```cpp
utils::checkTest(summary, 1, "coins = THHTHH",              // number, input description
                 "possible = true, flips = [1, 4, 0]",      // expected output ("" = PENDING)
                 formatCoinRemovalResult(removeCoins(6, {'T','H','H','T','H','H'})));  // actual output
```

- Write the expected output only after you have **verified it by hand**. An empty `""` reports PENDING.
- The expected text must match the task's `format...Result()` output exactly.
- If many answers are valid (tilings, colorings, seatings...), an exact text match may mark a correct but different answer as FAIL. If that happens, add your own small checker.
- The report needs at least three test cases per task.

## Team members and responsibilities

| Student | Name | Student ID | Task | Files |
|---------|------|------------|------|-------|
| 1 | _TBD_ | _TBD_ | Task 1 – Coin Removal (Greedy) | `include/task1_coin_removal.h`, `src/task1_coin_removal.cpp`, `tests/task1_tests.cpp` |
| 2 | _TBD_ | _TBD_ | Task 2 – Domino Tiling (Brute Force) | `include/task2_domino_tiling.h`, `src/task2_domino_tiling.cpp`, `tests/task2_tests.cpp` |
| 3 | _TBD_ | _TBD_ | Task 3 – Security Switches (Decrease and Conquer) | `include/task3_security_switches.h`, `src/task3_security_switches.cpp`, `tests/task3_tests.cpp` |
| 4 | _TBD_ | _TBD_ | Task 4 – Point Coloring (Iterative Improvement) | `include/task4_point_coloring.h`, `src/task4_point_coloring.cpp`, `tests/task4_tests.cpp` |
| 5 | _TBD_ | _TBD_ | Task 5 – King Arthur's Round Table (Dynamic Programming) | `include/task5_round_table.h`, `src/task5_round_table.cpp`, `tests/task5_tests.cpp` |
| 6 | _TBD_ | _TBD_ | Task 6 – Killing Squares (Dynamic Programming) | `include/task6_killing_squares.h`, `src/task6_killing_squares.cpp`, `tests/task6_tests.cpp` |
| 7 | _TBD_ | _TBD_ | Task 7 – Poisoned Wine (Divide and Conquer) | `include/task7_poisoned_wine.h`, `src/task7_poisoned_wine.cpp`, `tests/task7_tests.cpp` |
| 8 | _TBD_ | _TBD_ | Task 8 – Colored Tromino Tiling (Divide and Conquer) | `include/task8_tromino_tiling.h`, `src/task8_tromino_tiling.cpp`, `tests/task8_tests.cpp` |

### Shared files

`src/main.cpp`, `src/utils/*`, `include/utils/*` and `CMakeLists.txt` are shared by
everyone. Discuss changes to them with the team before committing.

### Workflow for each student

1. `git pull` to get the latest `main`.
2. Work only in your three task files.
3. Implement the algorithm in `src/taskN_*.cpp` with the required technique. Keep it free of console input/output.
4. Add at least three verified test cases in `tests/taskN_tests.cpp`.
5. Build, then run your task's custom input and tests from the menu.
6. Commit with a clear message (for example `Task 3: implement decrease-and-conquer solution`) and push.
   The course requires meaningful commits from every student.
