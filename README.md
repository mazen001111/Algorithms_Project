# EED461 Algorithms Project

Our group project for **EED461 – Design and Analysis of Algorithms** (2026/2027), Ain Shams University.

It's one C++ console program with eight problems. Each problem has to be solved with a specific
algorithmic technique. You open the program, pick a task from the menu, and then either type
your own input or run that task's test cases.

## The eight tasks

| # | Task | Technique | Owner |
|---|------|-----------|-------|
| 1 | Coin Removal | Greedy | Mazen Hesham |
| 2 | Domino Tiling | Brute Force | Mohamed Ahmed Amin |
| 3 | Security Switches | Decrease and Conquer | Hussein Mohamed Hussein |
| 4 | Point Coloring | Iterative Improvement | Omar Saeed Ellithy |
| 5 | King Arthur's Round Table | Dynamic Programming | Ahmed Eid Fares |
| 6 | Killing Squares | Dynamic Programming | Ahmed Waleed Hussien |
| 7 | Poisoned Wine | Divide and Conquer | Mohamed Ismail Mohamed |
| 8 | Colored Tromino Tiling | Divide and Conquer | Kevin Osama Ayed |

The full problem statements are in the official project PDF. Each task's header file in
`include/` starts with that task's official function signature.

## Your three files

Every student works only in their own three files. For example, for Task 2:

```
include/task2_domino_tiling.h     <- the function signature and result types (already done)
src/task2_domino_tiling.cpp       <- write your algorithm here
tests/task2_tests.cpp             <- write your test cases here
```

Inside `src/taskN_....cpp`, look for the `TODO` in the function at the top. That's the only
place your algorithm goes. Keep `cin` and `cout` out of it: the menu and the input screen
are already done for you.

Please don't change the shared files (`main.cpp`, `utils/`, `CMakeLists.txt`) without
telling the team first.

## How to run it (the easy way)

All you need is the **g++** compiler. Nothing else: no CMake, and no special editor setup.

- **Windows:** double-click **`run.bat`** in the project folder
  (or type `.\run.bat` in a terminal opened in the project folder).
- **Linux / macOS:** run `./run.sh` in a terminal opened in the project folder.

The script compiles the whole project and then starts the program. Run it again every time
you change your code. If the build fails, it shows the error and waits, so you can read it.

> **Don't have g++ on Windows?** Install [MSYS2](https://www.msys2.org), open the
> "MSYS2 MINGW64" terminal and run `pacman -S mingw-w64-x86_64-gcc`. Then add
> `C:\msys64\mingw64\bin` to your PATH. To check it worked, open a new terminal:
> `g++ --version` should print a version.

<details>
<summary>Other ways to build (CMake, VS Code, Visual Studio)</summary>

With CMake and Ninja installed (`pip install cmake ninja`):

```
cmake --preset default
cmake --build --preset default
```

Then run `.\build\algorithms_project.exe` (Windows) or `./build/algorithms_project`.

- **VS Code:** install the **CMake Tools** extension, open the folder, pick the **Default**
  preset, then press ▶ in the bottom status bar. Don't use the "Run C/C++ File" button.
  It compiles only the open file, so it always fails.
- **Visual Studio:** File → Open → Folder, select the project, then pick
  `algorithms_project.exe` as the startup item and press ▶.

</details>

## Trying your task (example: Task 2)

1. Get the latest code: `git pull`
2. Double-click `run.bat` (or run `./run.sh`).
3. Type `2` to open **Domino Tiling**.
4. Type `1` to enter your own input. For example:
   ```
   Enter board size n (2..8): 4
   Missing square 1 as "row col" (0..3): 0 0
   Missing square 2 as "row col" (0..3): 3 2
   ```
   Your result is printed, then you're back in the task menu.
5. Type `2` to run your test cases, or `0` to go back to the main menu.

## Writing test cases

Each test in `tests/taskN_tests.cpp` is one line, with:
- the test number
- a short description of the input
- the expected output
- the call to your function

```cpp
utils::checkTest(summary, 1, "n = 4, missing (0,0) and (3,2)",
                 "possible = true, dominoes = [...]",                     // expected output
                 formatDominoTilingResult(tileDominoes(4, {0, 0}, {3, 2}))); // actual output
```

- Leave the expected output as `""` until you've checked the answer by hand. The test then shows **PENDING**.
- When the expected output matches the actual output exactly, the test shows **PASS**. Otherwise it shows **FAIL**.
- The report needs at least **3 test cases** per task.

## Team

| Task | Name | Student ID | Files |
|------|------|------------|-------|
| 1 – Coin Removal | Mazen Hesham Mohammed | 2300624 | `task1_*` |
| 2 – Domino Tiling | Mohamed Ahmed Amin | 2300261 | `task2_*` |
| 3 – Security Switches | Hussein Mohamed Hussein | 2301036 | `task3_*` |
| 4 – Point Coloring | Omar Saeed Mohamed Ellithy | 2300241 | `task4_*` |
| 5 – King Arthur's Round Table | Ahmed Eid Fares | 2300061 | `task5_*` |
| 6 – Killing Squares | Ahmed Waleed Hussien | 2300682 | `task6_*` |
| 7 – Poisoned Wine | Mohamed Ismail Mohamed | 2300532 | `task7_*` |
| 8 – Colored Tromino Tiling | Kevin Osama Ayed | 2300358 | `task8_*` |

Commit your own work with clear messages (for example `Task 2: add brute force tiling`).
The course grades each student's commits.
