#include <iostream>
#include <vector>

using namespace std;

const int N = 9;
int step_count = 0;
// Limit the trace to prevent overwhelming output, while still showing the process
const int MAX_STEPS_TO_PRINT = 15; 

// Function to print the Sudoku board
void printBoard(const vector<vector<int>>& board) {
    for (int r = 0; r < N; r++) {
        if (r > 0 && r % 3 == 0) cout << "------+-------+------\n";
        for (int d = 0; d < N; d++) {
            if (d > 0 && d % 3 == 0) cout << "| ";
            if (board[r][d] == 0) cout << ". ";
            else cout << board[r][d] << " ";
        }
        cout << "\n";
    }
    cout << "\n";
}

// Check if it's safe to place 'num' at board[row][col]
bool isSafe(const vector<vector<int>>& board, int row, int col, int num)
//hecking Constraints This is where constraints happen.

/*/ Before placing a number, we check:
Is it already in the same row?
Is it already in the same column?
Is it already in the 3×3 box?
If any of these are violated → we cannot place the number.
This is exactly what prevents DFS from blindly trying impossible numbers. */ {
    // Check row and column
    for (int d = 0; d < N; d++) {
        if (board[row][d] == num) return false;
        if (board[d][col] == num) return false; // 
    }
    // Check 3x3 sub-grid
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[startRow + i][startCol + j] == num) return false;
        }
    }
    return true;
}

// Function to solve Sudoku using DFS and Backtracking
bool solveSudoku(vector<vector<int>>& board) {
    int row = -1;
    int col = -1;
    bool isEmpty = true; 
    /*
We scan the board to find the next empty cell (0).
If no empty cell exists → board is solved → return true.
This is the base case of recursion. 
    */    
    // Find the next empty cell (0)
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (board[i][j] == 0) {
                row = i;
                col = j;
                // We treat this empty cell as our current node in the decision tree
                isEmpty = false; 
                break;
            }
        }
        if (!isEmpty) break;
    }

    // No empty cells left, means we solved it!
    if (isEmpty) return true;

    // Try all possible numbers (1-9) - These are the branches of our tree
    for (int num = 1; num <= 9; num++) {
        if (isSafe(board, row, col, num)) {
            
            // Educational Highlight: Print the action for tracing
            if (step_count < MAX_STEPS_TO_PRINT) {
                step_count++;
                cout << "[Step " << step_count << "] Forward: Trying " << num << " at (" << row << ", " << col << ")\n";
            }
            
            // Assume correctness and place the number
            board[row][col] = num;      
            
            // Recursively attempt to fill the rest of the board (Moving deeper into the tree)
            if (solveSudoku(board)) {
                return true; 
            }
            
            // Educational Highlight: If recursive call returns false, we hit a dead end (conflict).
            // This triggers BACKTRACKING!
            if (step_count < MAX_STEPS_TO_PRINT) {
                cout << "[BACKTRACK]: Conflict found ahead. Reverting (" << row << ", " << col << ") from " << num << " back to empty (0).\n";
            }
            // Undo the choice
            board[row][col] = 0; // Backtracking 
            /*
        If the recursive call fails → dead end → we undo the number.
        DFS now tries the next number in the loop.
        This is backtracking in action
            
            */
        }
    }
    
    // Trigger backtrack if no number 1-9 is valid for the current cell
    return false; /*
         If no number 1–9 works → DFS tells the previous call: “I hit a dead end.”
        Backtracking continues until some alternative works or we reach the top.
    */
}

int main() {
    // 0 represents empty cells
    vector<vector<int>> board = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    cout << "--- Initial Sudoku Board ---\n";
    printBoard(board);
    
    cout << "--- DFS Solving Trace (Showing first " << MAX_STEPS_TO_PRINT << " steps) ---\n";
    
    if (solveSudoku(board)) {
        cout << "\n--- Fully Solved Board ---\n";
        printBoard(board);
    } else {
        cout << "No solution exists.\n";
    }

    return 0;
}
