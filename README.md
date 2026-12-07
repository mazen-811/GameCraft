# Gamecraft

A modular board game suite in C++ built on top of a given OOP framework (`BoardGame_Framework.h`).
Developed for **CS213: Programming II (Object Oriented Programming)** at the Faculty of Computing and Artificial Intelligence, Cairo University.

## Overview

Each game extends the framework's core abstractions (`Board<T>`, `Player<T>`, `UI<T>`) without modifying any framework code, following the **Open/Closed Principle**. All games run through the same `GameEngine<T>`.

## Games and Status

| Game | Lead |
|---|---|
| Numerical Tic-Tac-Toe | Ahmed Khaled |
| Infinity Tic-Tac-Toe | Abahour Hany |
| Memory Tic-Tac-Toe | Mazen Mohamed |
| Unified game menu | Mazen Mohamed |
| Project report | Ahmed Khaled |

### Numerical Tic-Tac-Toe

A 3x3 game where Player 1 places odd numbers (1, 3, 5, 7, 9) and Player 2 places even numbers (2, 4, 6, 8), each number used once. A player wins by completing a row, column or diagonal of three numbers that add up to exactly 15. A full board with no such line is a draw.

### Infinity Tic-Tac-Toe

A 3x3 game where, after six moves have been played, the oldest mark on the board vanishes after each turn, so no player ever has more than three marks on the board. The game ends only when a player aligns three marks.

### Memory Tic-Tac-Toe

A 3x3 game where every mark is hidden as soon as it is placed. The board stores the real marks internally and displays only `?` for occupied cells. Playing on an occupied cell is rejected, and all marks are revealed when the game ends. Players can be Human, Random or a Minimax AI.

## Build and Run

1. Open the project in **Visual Studio** and create a Console project.
2. Add all source files and the framework header.
3. Set the language standard to **ISO C++17** (Project Properties, C/C++, Language), since the framework uses `std::optional`.
4. Make sure the project contains only one `main()`.
5. Build and run.

## Team

| Name | ID |
|---|---|
| Mazen Mohamed | 20242256 |
| Ahmed Khaled | 20250023 |
| Abahour Hany | 20250002 |

**Section:** S17, S18  
**Instructor:** Dr. Mohammad El-Ramly

## Git Workflow

- Each member works on their own branch.
- Changes are merged into `main` through pull requests.
- Another member reviews the code before merging.
