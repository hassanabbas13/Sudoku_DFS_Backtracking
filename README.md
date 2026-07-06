# Sudoku Solver & Backtracking Visualizer

> A hands-on way to *see* how a computer solves Sudoku — by making guesses, reaching dead ends, and stepping back to try again.

---

## Overview

Most Sudoku programs simply print the answer. This project does the opposite: it reveals the **thinking process** behind the solution. You can watch the solver work through a puzzle in real time, or step into its shoes and solve one yourself with guidance along the way.

The project comes in two forms — a polished web application and a set of lightweight command-line programs — both built on the same underlying solving method.

---

## Highlights

- **Interactive web app** with three ways to explore a puzzle
- **Multiple board sizes** — 4×4, 6×6, 8×8, and 9×9
- **Real-time visualization** of every guess and every step back
- **Guided practice mode** that teaches the method as you play
- **Command-line versions** for a simpler, text-based view

---

## The Web Application

**File:** `sudoku_visualizer.html` — open it in any web browser. No installation or setup required.

It offers three modes:

| Mode | What you do |
| :--- | :--- |
| **Auto Solve** | Sit back and watch the puzzle solve itself, one move at a time. |
| **Guided Practice** | Fill in the numbers yourself while the app warns you before you reach a dead end. |
| **Free Play** | Solve at your own pace, with clash detection and hints available whenever you need them. |

---

## Command-Line Programs

For a simpler, text-only experience, four small programs are included. Each presents the same solving method in a different way.

| Program | Board | Description |
| :--- | :--- | :--- |
| `sudoku_dfs.cpp` | 9×9 | The core solver. Prints each move it makes as it works toward the answer. A good place to start. |
| `sudoku_dfs_animated.cpp` | 9×9 | The same solver, animated on screen so you can watch it fill in numbers and step back from mistakes. |
| `sudoku6x6_animated.cpp` | 6×6 | The animated solver on a smaller board — quicker and easier to follow. |
| `sudoku_interactive.cpp` | 6×6 | A practice mode where *you* enter the numbers. The program checks the rules, warns you about dead ends, and guides you back on track. |

---

## Getting Started

### Running the Web App

Double-click `sudoku_visualizer.html`, or open it from your browser. That's all.

### Running the Command-Line Programs

These require a C++ compiler (such as `g++`). Compile a program, then run it:

```bash
g++ sudoku_dfs.cpp -o sudoku_dfs
./sudoku_dfs
```

> **Note:** The animated and practice programs are designed for **Windows**, as they rely on Windows console features for the screen animation and colors.

---

## How It Works

The solver approaches a puzzle much like a careful person would:

1. **Find** the first empty square.
2. **Try** a number that doesn't clash with anything already in the same row, column, or box.
3. **Move on** to the next empty square and repeat.
4. **Step back** if it gets stuck — erase the last guess and try a different number instead.

This "try, and step back when stuck" strategy is known as **backtracking**. Following each path as far as possible before stepping back is called **Depth-First Search**. Together, they let the program explore every possibility in an orderly way until the board is complete.

### Time & Space Complexity

- **Time — worst case `O(N^E)`:** the solver may try up to `N` numbers in each empty cell, across `E` empty cells. In practice it runs far faster, because the row, column, and box rules rule out most options immediately and cut off dead-end paths early.
- **Space — `O(N²)`:** the board itself, plus the chain of guesses currently being explored.

*(Here `N` is the board size — 9 on a standard 9×9 puzzle — and `E` is the number of empty cells.)*

---

## Project Files

| File | Purpose |
| :--- | :--- |
| `sudoku_visualizer.html` | The web application |
| `sudoku_dfs.cpp` | Core command-line solver |
| `sudoku_dfs_animated.cpp` | Animated 9×9 solver |
| `sudoku6x6_animated.cpp` | Animated 6×6 solver |
| `sudoku_interactive.cpp` | Guided practice mode |
| `sudoku_dfs_explanation.md` | A written explanation of the solving method |
