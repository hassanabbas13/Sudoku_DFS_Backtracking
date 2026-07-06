# Solving Sudoku using Depth-First Search (DFS)

## 1. Introduction to DFS

Depth-First Search (DFS) is a fundamental traversing algorithm used in computer science to search through tree or graph data structures.

The core philosophy of DFS is to go as **deep as possible** down a single path before retreating. If it reaches a "dead end"—a point where it is impossible to move forward—it **"backtracks"** to the last valid intersection and tries the next available path. DFS is a "brute-force" methodology, meaning it systematically and exhaustively searches every possibility until it finds the correct answer.

## 2. Why Sudoku is the Perfect Example of DFS

### Algorithmic Depth: Beyond "Maze Walking"

While DFS is often demonstrated by solving simple mazes, Sudoku highlights its true **Algorithmic Depth**. In a maze, you only worry about physical walls. In Sudoku, the "walls" are invisible mathematical rules.

Sudoku illustrates the three pillars of DFS perfectly:

1. **Recursion:** The algorithm calls itself to solve a smaller version of the problem (the next empty cell) until the entire grid is full.
2. **Deterministic Path Exploration:** DFS explores every possible number (1-9) in a specific order, ensuring no potential solution is missed.
3. **Backtracking:** This is the "undo" mechanism. When a choice leads to a dead end, DFS retracts its steps to the last valid state and pivots to a new branch.

### Sudoku as a Constraint Satisfaction Problem (CSP)

In computer science, Sudoku is technically a **Constraint Satisfaction Problem**.

* **Variables:** The 81 empty cells.
* **Domains:** The numbers 1 through 9.
* **Constraints:** The Row, Column, and 3x3 Box rules.

DFS handles these constraints by maintaining a **"Valid Choices"** list for every cell. It only explores "visited" paths that satisfy all constraints simultaneously, significantly pruning the search tree.

## 3. How DFS Actually Solves Sudoku

The algorithm treats the blank Sudoku board as a massive decision tree. Here is the step-by-step logic the algorithm follows:

### Step 1: Find an Empty Cell

The algorithm scans the board (usually left-to-right, top-to-bottom) and finds the first cell containing a `0` (an empty space).

### Step 2: Try a Number (1-9)

The algorithm attempts to place a number in the empty cell. It checks the three golden rules of Sudoku:

* Is the number in the same row?
* Is the number in the same column?
* Is the number in the same 3x3 sub-grid?

If a number violates any of these, it tries the next one.

### Step 3: Plunge Deeper (Recursion)

Once a legal number is placed, DFS moves to the *next* empty cell and repeats the process. It plunges deeper, stacking guess upon guess.

### Step 4: Backtracking

Eventually, DFS may reach a cell where **none** of the numbers 1-9 are legal. It has hit a Dead End. It then returns to the previous cell, erases its guess, and tries the next available number.

## 4. Real-World Applications

The DFS/Backtracking logic used in this project isn't just for games; it powers complex systems such as:

* **Automated Scheduling:** Assigning shifts to employees while respecting constraints like "no double shifts" or "required certifications."
* **Map Coloring:** Ensuring no two adjacent countries on a map have the same color.
* **Circuit Design:** Routing wires on a microchip without them overlapping.

## 5. Complexity Analysis

*(Here `N` is the board size — 9 on a standard 9×9 puzzle — and `E` is the number of empty cells.)*

### Time Complexity: O(N^E)

In the absolute worst-case, the algorithm may try up to `N` numbers (the board size) in each of the `E` empty cells. While most branches are "pruned" quickly by the row, column, and box rules, the theoretical upper bound is exponential.

### Space Complexity: O(N²)

The board itself takes `O(N²)` space. The algorithm adds very little on top: it only stores the current path of guesses in the **Call Stack**, which is at most `O(E)`. That is why DFS is memory-efficient — it never keeps more than one path in memory at a time.
