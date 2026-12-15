# Gamecraft

A modular board game suite in C++ built on top of a given OOP framework (`BoardGame_Framework.h`).
Developed for **CS213: Programming II (Object Oriented Programming)** at the Faculty of Computing and Artificial Intelligence, Cairo University.

## Overview

Each game extends the framework's core abstractions (`Board<T>`, `Player<T>`, `UI<T>`) without modifying any framework code, following the **Open/Closed Principle**. All games run through the same `GameEngine<T>`.

The suite comes in two front ends that share exactly the same game classes:

- **Console version** (`main.cpp`): a text menu and a blocking game loop using `engine.run()`.
- **Windows GUI version** (`GameCraft-Windows.cpp`): a native Win32 window with a game menu, driven by `engine.submit_move()` and `engine.step_ai()`.

Every game supports three player types: **Human**, **Random Computer** and **Smart AI** (minimax).

## Games and Status

| Game | Lead |
|---|---|
| Numerical Tic-Tac-Toe | Ahmed Khaled |
| Infinity Tic-Tac-Toe | Abahour Hany |
| Memory Tic-Tac-Toe | Mazen Mohamed |
| Unified game menu (console) | Mazen Mohamed |
| Windows GUI | Team |
| Project report | Ahmed Khaled |

### Numerical Tic-Tac-Toe

A 3x3 game where Player 1 places odd numbers (1, 3, 5, 7, 9) and Player 2 places even numbers (2, 4, 6, 8), each number used once. A player wins by completing a row, column or diagonal of three numbers that add up to exactly 15. A full board with no such line is a draw.

### Infinity Tic-Tac-Toe

A 3x3 game where, after six moves have been played, the oldest mark on the board vanishes after each turn, so no player ever has more than three marks on the board. The game ends only when a player aligns three marks.

### Memory Tic-Tac-Toe

A 3x3 game where every mark is hidden as soon as it is placed. The board stores the real marks internally and displays only `?` for occupied cells. Playing on an occupied cell is rejected, and all marks are revealed when the game ends. Players can be Human, Random or a Minimax AI.

## Project Structure

| File | Purpose |
|---|---|
| `BoardGame_Framework.h` | Given framework (never modified) |
| `Numerical_TTT.h / .cpp` | Numerical Tic-Tac-Toe board, AI player and console UI |
| `InfinityTicTacToe.h / .cpp` | Infinity Tic-Tac-Toe board, AI player and console UI |
| `memory_tic_tac_toe.h / .cpp` | Memory Tic-Tac-Toe board, AI player and console UI |
| `main.cpp` | Console entry point and game menu |
| `GameCraft-Windows.cpp` | Windows GUI entry point (contains its own `WinMain`) |

### How the GUI is organized

- `IGameSession`: the small interface the window talks to, so the window code has no templates.
- `GameSessionBase<T>`: wraps one `bgf::GameEngine<T>`, so it works for both `char` games (Infinity, Memory) and the `int` game (Numerical).
- `CharSession` and `NumericalSession`: game-specific details, such as how a cell is displayed and which symbol a click places (Numerical lets the player pick a number first).
- A game list (`BuildGameList()`) fills the menu. Adding a game means adding one entry.
- A timer runs the turns of Random and Smart AI players through `step_ai()`, so AI vs AI games can be watched move by move.

## Build and Run

Both versions use the **same** source files. Only the entry point differs, so there must be **only one entry point in each project**: `main.cpp` for the console, `GameCraft-Windows.cpp` for the GUI.

### Requirements

- Windows 10 or 11
- **Visual Studio 2022** (or 2019) with the **Desktop development with C++** workload (install it from the Visual Studio Installer if it is missing)
- No third-party libraries are needed

### Option A: Console version

1. In Visual Studio choose **Create a new project**, then **Empty Project** (C++), and name it `GameCraft`.
2. Copy all files into the project folder (next to the `.vcxproj` file): `BoardGame_Framework.h`, the three game `.h`/`.cpp` pairs, and `main.cpp`.
3. In Solution Explorer: right click **Header Files**, **Add**, **Existing Item** and add the `.h` files. Do the same for **Source Files** with the `.cpp` files.
4. **Do not add `GameCraft-Windows.cpp`.**
5. Open **Project Properties**, set **Configuration** to **All Configurations**, then go to **C/C++, Language, C++ Language Standard** and choose **ISO C++17 Standard (/std:c++17)**. The code uses `std::optional` and structured bindings.
6. In **Linker, System, SubSystem** choose **Console (/SUBSYSTEM:CONSOLE)**.
7. Choose **Debug** and **x64**, press **Ctrl+Shift+B** to build, then **Ctrl+F5** to run.

### Option B: Windows GUI version

1. Create a second **Empty Project** (for example `GameCraftGUI`), or a separate project in the same solution.
2. Copy the same files into its folder, but this time use `GameCraft-Windows.cpp` **instead of** `main.cpp`.
3. Add the `.h` and `.cpp` files as in Option A. **Do not add `main.cpp`.**
4. Set **C/C++, Language, C++ Language Standard** to **ISO C++17 (/std:c++17)**.
5. In **Linker, System, SubSystem** choose **Windows (/SUBSYSTEM:WINDOWS)**. Otherwise the build fails with `LNK2019 unresolved external symbol main`.
6. Choose **Debug** and **x64**, press **Ctrl+Shift+B** to build, then **Ctrl+F5** to run.

### Using the GUI

1. Choose the game from the **Game** list.
2. Choose the type of **Player 1** and **Player 2** (Human, Random Computer or Smart AI).
3. Press **New Game**. A new game can be started at any time, even in the middle of a game.
4. Click a cell to play. In **Numerical Tic-Tac-Toe**, first pick a number from the row of buttons under the board, then click a cell. Only your own unused numbers are enabled.
5. When the game ends, a message shows the result, and Memory Tic-Tac-Toe reveals all marks.

### Troubleshooting

| Problem | Fix |
|---|---|
| `LNK2019 ... main` | The SubSystem is still **Console** in the GUI project. Set it to **Windows**. |
| Errors on `auto [x, y]` or `std::optional` | The language standard is older than C++17. Set it to C++17. |
| `WinMain` or `main` defined twice | Both `main.cpp` and `GameCraft-Windows.cpp` are in the same project. Keep only one. |
| `cannot open include file` | A `.h` file is not in the project folder or was not added to the project. |
| The Numerical Smart AI pauses for about a second on its first move | It searches several moves ahead on the window thread. This is expected. |

## Git Workflow

- Each member works on their own branch.
- Changes are merged into `main` through pull requests.
- Another member reviews the code before merging.
- Add a `.gitignore` that excludes `x64/`, `Debug/`, `Release/`, `.vs/`, `*.exe` and `*.obj`, so no build output is committed or submitted.

## Team

| Name | ID |
|---|---|
| Mazen Mohamed | 20242256 |
| Ahmed Khaled | 20250023 |
| Abahour Hany | 20250002 |
| Yousef Amen Khaled | 20250758 |

**Section:** S17, S18  
**Instructor:** Dr. Mohammad El-Ramly
