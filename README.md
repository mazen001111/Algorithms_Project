# CSE431s Algorithms Project

**CSE431s (UG2023) – Design and Analysis of Algorithms (2026/2027)**
Ain Shams University, Faculty of Engineering – Computer Engineering and Software Systems Program

This repository contains our solutions to the eight project tasks. Each task is solved with the
algorithmic technique assigned in the project requirements. All eight tasks are in one C++17
console program. From its menu you can run any task on your own input, or run that task's
prepared test cases.

## Team

| Task | Technique | Student | ID |
|------|-----------|---------|----|
| 1 – Coin Removal | Greedy | Mazen Hesham Mohammed | 2300624 |
| 2 – Domino Tiling | Brute Force | Mohamed Ahmed Amin | 2300261 |
| 3 – Security Switches | Decrease and Conquer | Hussein Mohamed Hussein | 2301036 |
| 4 – Point Coloring | Iterative Improvement | Omar Saeed Mohamed Ellithy | 2300241 |
| 5 – King Arthur's Round Table | Dynamic Programming | Ahmed Eid Fares | 2300061 |
| 6 – Killing Squares | Dynamic Programming | Ahmed Waleed Hussien | 2300682 |
| 7 – Poisoned Wine | Divide and Conquer | Mohamed Ismail Mohamed | 2300532 |
| 8 – Colored Tromino Tiling | Divide and Conquer | Kevin Osama Ayed | 2300358 |

## Running the program

The only requirement is a C++17 compiler (**g++**).

- **Windows:** double-click **`run.bat`** in the project folder, or run `.\run.bat` from a terminal there.
- **Linux / macOS:** run `./run.sh` from a terminal in the project folder.

The script compiles the whole project and starts the program.

Using the program:

1. The main menu lists the eight tasks. Enter a number from `1` to `8` to open one, or `0` to exit.
2. Inside a task:
   - `1` **Enter Custom Input**: type your own input. It is checked against the problem's
     constraints before the algorithm runs, then the result is printed.
   - `2` **Run All Test Cases**: runs the task's prepared test cases. For each one it shows the
     input, the expected and actual output, and PASS or FAIL, followed by a summary.
   - `0` returns to the main menu.

<details>
<summary>Building with CMake instead</summary>

```
cmake -S . -B build
cmake --build build
```

Then run `build/algorithms_project` (with Visual Studio: `build\Debug\algorithms_project.exe`).

</details>

## Where each solution is

Each task has three files. The file names follow the task number:

| Task | Algorithm (`src/`) | Function | Test cases (`tests/`) |
|------|--------------------|----------|-----------------------|
| 1 | `task1_coin_removal.cpp` | `removeCoins` | `task1_tests.cpp` |
| 2 | `task2_domino_tiling.cpp` | `tileDominoes` | `task2_tests.cpp` |
| 3 | `task3_security_switches.cpp` | `turnOffSwitches` | `task3_tests.cpp` |
| 4 | `task4_point_coloring.cpp` | `colorPoints` | `task4_tests.cpp` |
| 5 | `task5_round_table.cpp` | `seatKnights` | `task5_tests.cpp` |
| 6 | `task6_killing_squares.cpp` | `breakAllSquares` | `task6_tests.cpp` |
| 7 | `task7_poisoned_wine.cpp` | `designWineTests` | `task7_tests.cpp` |
| 8 | `task8_tromino_tiling.cpp` | `tileTromino` | `task8_tests.cpp` |

- **`src/taskN_*.cpp`: the algorithm.** It is the first function in the file, under the
  heading `===== The algorithm`, together with any helper functions it uses. It only
  takes parameters and returns a result. It never reads input or prints anything.
- **`include/taskN_*.h`: the interface.** It holds the function signature, which matches the
  official one in the requirements, plus the result types and a short note on how inputs and
  outputs are represented.
- **`tests/taskN_tests.cpp`: the test cases.** Each test gives the input, the expected output,
  and the call to the algorithm.

### Supporting code (input/output only, not part of the solutions)

These files only handle the console and the build. They contain no problem-solving logic:

| File | Purpose |
|------|---------|
| `src/main.cpp` | The main menu |
| `src/utils/console_utils.cpp`, `include/utils/console_utils.h` | Reading and validating keyboard input, the task submenu |
| `src/utils/test_utils.cpp`, `include/utils/test_utils.h` | Printing PASS / FAIL and the test summary |
| In each `src/taskN_*.cpp`, below the algorithm | `format...()` turns a result into text; `runTaskNCustomInput()` reads the user's input; `runTaskN()` is the task menu |
| `run.bat`, `run.sh`, `CMakeLists.txt`, `CMakePresets.json` | Building and running |

## Conventions

- All indices (rows, columns, positions, knights, barrels, testers) are **zero-based**.
- Each header starts with the official function signature from the requirements. Where the
  official output needed a concrete C++ form, the header explains the choice. For example, in
  Task 6 each toothpick also records whether it is horizontal or vertical, because a
  `(row, col)` pair alone does not say which.
- A few inputs have an upper limit in custom-input mode only, to keep the console output
  readable: Task 3 `n ≤ 20`, Task 6 `n ≤ 10`, Task 8 `n ≤ 6`. These limits are not part of
  the problems.
