#include <iostream>
#include <vector>
#include <thread>
#include <chrono>

using namespace std;

const int N = 9;
int step_count = 0;

// Windows clear screen. Use "clear" if on Mac/Linux
void clearScreen() {
    system("cls");
}

void printBoard(const vector<vector<int>>& board, int currRow = -1, int currCol = -1, int tryingNum = -1, string action = "") {
    clearScreen();
    cout << "=== SUDOKU DFS & BACKTRACKING VISUALIZER ===\n\n";
    cout << "Step: " << step_count << " | " << action << "\n";
    if (currRow != -1) {
        cout << "Cell: (" << currRow << ", " << currCol << ") | Trying: " << tryingNum << "\n\n";
    } else {
        cout << "\n\n";
    }

    for (int r = 0; r < N; r++) {
        if (r > 0 && r % 3 == 0) cout << "------+-------+------\n";
        for (int d = 0; d < N; d++) {
            if (d > 0 && d % 3 == 0) cout << "| ";
            
            // Highlight the current cell we are modifying
            if (r == currRow && d == currCol) {
                cout << "[" << tryingNum << "]";
            } 
            else if (board[r][d] == 0) cout << ". ";
            else cout << board[r][d] << " ";
        }
        cout << "\n";
    }
    cout << "\n";
    
    // Pause for 150 milliseconds so the audience can watch it think
    this_thread::sleep_for(chrono::milliseconds(150));
}

bool isSafe(const vector<vector<int>>& board, int row, int col, int num) {
    for (int d = 0; d < N; d++) {
        if (board[row][d] == num) return false;
        if (board[d][col] == num) return false;
    }
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[startRow + i][startCol + j] == num) return false;
        }
    }
    return true;
}

bool solveSudoku(vector<vector<int>>& board) {
    int row = -1, col = -1;
    bool isEmpty = true;
    
    for (int i = 0; i < N && isEmpty; i++) {
        for (int j = 0; j < N; j++) {
            if (board[i][j] == 0) {
                row = i; col = j;
                isEmpty = false; 
                break;
            }
        }
    }

    if (isEmpty) return true;

    for (int num = 1; num <= 9; num++) {
        if (isSafe(board, row, col, num)) {
            step_count++;
            
            // Show the forward guess
            board[row][col] = num; 
            printBoard(board, row, col, num, "FORWARD SEARCH (Going deeper)");
            
            if (solveSudoku(board)) return true; 
            
            // Show the backtrack
            step_count++;
            printBoard(board, row, col, num, "BACKTRACKING! (Hit a dead end, undoing)");
            // Pause significantly so the audience can see the algorithm made a mistake and is erasing it
            this_thread::sleep_for(chrono::milliseconds(2500)); 
            board[row][col] = 0; 
        }
    }
    return false;
}

int main() {
    // A slightly easier board so the animation finishes in about 15-20 seconds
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

    cout << "Press Enter to start the DFS visualization...";
    cin.get();
    
    if (solveSudoku(board)) {
        printBoard(board, -1, -1, -1, "SOLVED!");
    } else {
        cout << "No solution exists.\n";
    }

    return 0;
}
