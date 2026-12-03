# Team guide: what you need to do

Everything is already set up: the menu, the input screens and the test runner.
Your job is to **write your algorithm** and **add your test cases**. You only touch your own
three files (Task 2 as the example):

| File | What you do there |
|------|-------------------|
| `src/task2_domino_tiling.cpp` | Write your algorithm inside the first function, where it says `TODO`. You may add helper functions above it. |
| `tests/task2_tests.cpp` | Fill in at least 3 test cases (see below). |
| `include/task2_domino_tiling.h` | Usually nothing. It already has the official signature. Only change it if your result needs an extra field. |

Rules:
- Use **your task's required technique** (it's on the first line of your header file).
- **No `cin` or `cout` inside your algorithm.** It gets its input from the parameters and returns the result.
- Don't edit other people's files, `main.cpp`, `utils/` or the build files. If you think they need
  a change, tell the team.

## 1. One-time setup

1. Accept the GitHub invitation to the repository (Mazen will add you as a collaborator).
2. Make sure `g++ --version` works in a terminal. If it doesn't, see "Don't have g++?" below.
3. Tell Git who you are. Use the email of your GitHub account, so the commits count as yours:
   ```
   git config --global user.name  "Your Name"
   git config --global user.email "your-github-email@example.com"
   ```
4. Download the project:
   ```
   git clone https://github.com/mazen001111/Algorithms_Project.git
   cd Algorithms_Project
   ```

## 2. Write and try your code

1. Before you start each time, get the latest code: `git pull`
2. Write your algorithm in `src/taskN_....cpp`.
3. Run **`run.bat`** (Windows, double-click) or **`./run.sh`** (Linux/macOS).
   Open your task, try **1 – Enter Custom Input** with a few inputs, and check the answers by hand.

## 3. Add your test cases

In `tests/taskN_tests.cpp`, each test is one `checkTest` call. Put the expected output in the
quotes, written **exactly** as the program prints it:

```cpp
utils::checkTest(summary, 1, "n = 4, missing (0,0) and (3,2)",
                 "possible = true, dominoes = [...]",          // <- expected output
                 formatDominoTilingResult(tileDominoes(4, {0, 0}, {3, 2})));
```

- Leave it as `""` until you've checked the answer yourself. The test then shows PENDING.
- Run the program, choose your task, then **2 – Run All Test Cases**. All your tests should say **PASS**.
- You need at least 3 test cases, which also go in the report with screenshots.

## 4. Commit and push

When something works (you don't have to wait until everything is finished), commit and push:

```
git pull
git add src/task2_domino_tiling.cpp tests/task2_tests.cpp
git commit -m "Task 2: implement brute force tiling"
git push
```

- Add **only your own files** by name. Don't use `git add .`, which can pick up build files or other changes.
- Write a short message that says what you did, for example `Task 2: add test cases`.
- **Commit several times** as you go. The course grades each student's commits.
- If `git push` is rejected because someone else pushed first, run `git pull`, then `git push` again.
  **Never use `git push --force`.**
- If `git pull` reports a *conflict*, stop and ask Mazen before doing anything else.

## Don't have g++? (Windows)

1. Install [MSYS2](https://www.msys2.org).
2. Open the **MSYS2 MINGW64** terminal and run: `pacman -S mingw-w64-x86_64-gcc`
3. Add `C:\msys64\mingw64\bin` to your Windows PATH: Start → "Edit environment variables for
   your account" → Path → New.
4. Open a new terminal. `g++ --version` should now print a version.
