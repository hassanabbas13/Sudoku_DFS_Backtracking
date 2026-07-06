#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <string>

using namespace std;

const int N = 6;
int step_count = 0;

void clearScreen() {
    system("cls");
}

void printBoard(const vector<vector<int>>& board, int currRow = -1, int currCol = -1, int tryingNum = -1, string action = "") {
    clearScreen();
    cout << "=== 6x6 SUDOKU DFS & BACKTRACKING VISUALIZER ===\n\n";
    cout << "Step: " << step_count << " | " << action << "\n";
    if (currRow != -1) {
        cout << "Cell: (" << currRow << ", " << currCol << ") | Trying: " << tryingNum << "\n\n";
    } else {
        cout << "\n\n";
    }

    for (int r = 0; r < N; r++) {
        if (r > 0 && r % 2 == 0) cout << "-------+-------\n";
        for (int d = 0; d < N; d++) {
            if (d > 0 && d % 3 == 0) cout << "| ";
            
            if (r == currRow && d == currCol) {
                cout << "[" << tryingNum << "]";
            } 
            else if (board[r][d] == 0) cout << ". ";
            else cout << board[r][d] << " ";
        }
        cout << "\n";
    }
    cout << "\n";
    this_thread::sleep_for(chrono::milliseconds(300));
}

bool isSafe(const vector<vector<int>>& board, int row, int col, int num) {
    for (int d = 0; d < N; d++) {
        if (board[row][d] == num) return false;
        if (board[d][col] == num) return false;
    }
    // 6x6 Sudoku uses 2x3 sub-grids
    int startRow = row - row % 2;
    int startCol = col - col % 3;
    for (int i = 0; i < 2; i++) {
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

    for (int num = 1; num <= N; num++) {
        if (isSafe(board, row, col, num)) {
            step_count++;
            board[row][col] = num; 
            printBoard(board, row, col, num, "FORWARD SEARCH (Going deeper)");
            
            if (solveSudoku(board)) return true; 
            
            step_count++;
            printBoard(board, row, col, num, "BACKTRACKING! (Dead end. Erasing " + to_string(num) + " at (" + to_string(row) + ", " + to_string(col) + "))");
            this_thread::sleep_for(chrono::milliseconds(2500)); 
            board[row][col] = 0; 
        }
    }
    return false;
}

int main() {
    // 6x6 board designed to force backtracking
    vector<vector<int>> board = {
        {1, 0, 3,  0, 0, 0},
        {4, 0, 6,  0, 0, 0},
        {0, 0, 0,  1, 0, 3},
        {0, 0, 0,  4, 0, 6},
        {0, 1, 0,  0, 0, 0},
        {0, 0, 0,  0, 0, 0}
    };

    cout << "Press Enter to start the 6x6 DFS visualization...";
    cin.get();
    
    if (solveSudoku(board)) {
        printBoard(board, -1, -1, -1, "SOLVED!");
    } else {
        cout << "No solution exists.\n";
    }

    return 0;
}
