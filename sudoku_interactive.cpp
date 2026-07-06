#include <iostream>
#include <vector>
#include <string>

using namespace std;

const int N = 6;
const int BOX_ROWS = 2;
const int BOX_COLS = 3;

// Color codes for Windows console
void setColor(int color) {
    // 7=white, 10=green, 12=red, 11=cyan, 14=yellow, 13=magenta
    system(("color 0" + string(1, "0123456789ABCDEF"[color])).c_str());
}

void printBoard(const vector<vector<int>>& board, const vector<vector<bool>>& given, int currRow = -1, int currCol = -1) {
    system("cls");
    cout << "============================================\n";
    cout << "   INTERACTIVE DFS SUDOKU TUTOR (6x6)\n";
    cout << "   You are the algorithm! Enter numbers.\n";
    cout << "============================================\n\n";
    
    cout << "     ";
    for (int c = 0; c < N; c++) {
        cout << " " << c << " ";
        if ((c + 1) % BOX_COLS == 0 && c < N - 1) cout << "  ";
    }
    cout << "\n     ";
    for (int c = 0; c < N; c++) {
        cout << "---";
        if ((c + 1) % BOX_COLS == 0 && c < N - 1) cout << "--";
    }
    cout << "\n";

    for (int r = 0; r < N; r++) {
        if (r > 0 && r % BOX_ROWS == 0) {
            cout << "     ";
            for (int c = 0; c < N; c++) {
                cout << "---";
                if ((c + 1) % BOX_COLS == 0 && c < N - 1) cout << "++";
            }
            cout << "\n";
        }
        cout << "  " << r << " | ";
        for (int d = 0; d < N; d++) {
            if (d > 0 && d % BOX_COLS == 0) cout << "| ";
            
            if (r == currRow && d == currCol) {
                cout << "[?]";
            } else if (board[r][d] == 0) {
                cout << " . ";
            } else if (given[r][d]) {
                cout << " " << board[r][d] << " ";   // fixed clue
            } else {
                cout << "<" << board[r][d] << ">";    // your placement
            }
        }
        cout << "|";
        cout << "\n";
    }
    
    cout << "     ";
    for (int c = 0; c < N; c++) {
        cout << "---";
        if ((c + 1) % BOX_COLS == 0 && c < N - 1) cout << "--";
    }
    cout << "\n\n";
    cout << "  Legend:   1 = fixed clue    <1> = your move    [?] = current cell\n\n";
}

bool isSafe(const vector<vector<int>>& board, int row, int col, int num) {
    for (int d = 0; d < N; d++) {
        if (board[row][d] == num) return false;
        if (board[d][col] == num) return false;
    }
    int sr = row - row % BOX_ROWS;
    int sc = col - col % BOX_COLS;
    for (int i = 0; i < BOX_ROWS; i++)
        for (int j = 0; j < BOX_COLS; j++)
            if (board[sr + i][sc + j] == num) return false;
    return true;
}

// Get specific conflict reason
string getConflictReason(const vector<vector<int>>& board, int row, int col, int num) {
    for (int d = 0; d < N; d++) {
        if (board[row][d] == num)
            return "ROW CONFLICT: " + to_string(num) + " already exists in row " + to_string(row) + " at column " + to_string(d) + ".";
        if (board[d][col] == num)
            return "COLUMN CONFLICT: " + to_string(num) + " already exists in column " + to_string(col) + " at row " + to_string(d) + ".";
    }
    int sr = row - row % BOX_ROWS;
    int sc = col - col % BOX_COLS;
    for (int i = 0; i < BOX_ROWS; i++)
        for (int j = 0; j < BOX_COLS; j++)
            if (board[sr + i][sc + j] == num)
                return "BOX CONFLICT: " + to_string(num) + " already exists in the sub-grid at (" + to_string(sr + i) + ", " + to_string(sc + j) + ").";
    return "";
}

// Silent solver - checks if the board can be solved from its current state
bool canSolve(vector<vector<int>>& board) {
    int row = -1, col = -1;
    for (int i = 0; i < N && row == -1; i++)
        for (int j = 0; j < N; j++)
            if (board[i][j] == 0) { row = i; col = j; break; }
    if (row == -1) return true;

    for (int num = 1; num <= N; num++) {
        if (isSafe(board, row, col, num)) {
            board[row][col] = num;
            if (canSolve(board)) return true;
            board[row][col] = 0;
        }
    }
    return false;
}

// Find the correct number for a cell (the one that leads to a solution)
int findCorrectNumber(vector<vector<int>>& board, int row, int col) {
    for (int num = 1; num <= N; num++) {
        if (isSafe(board, row, col, num)) {
            board[row][col] = num;
            vector<vector<int>> copy = board;
            if (canSolve(copy)) {
                board[row][col] = 0;
                return num;
            }
            board[row][col] = 0;
        }
    }
    return -1; // No valid number - needs backtracking from earlier
}

int main() {
    vector<vector<int>> board = {
        {1, 0, 3, 0, 0, 0},
        {4, 0, 6, 0, 0, 0},
        {0, 0, 0, 1, 0, 3},
        {0, 0, 0, 4, 0, 6},
        {0, 1, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0}
    };

    // Track which cells are given (pre-filled)
    vector<vector<bool>> given(N, vector<bool>(N, false));
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (board[i][j] != 0) given[i][j] = true;

    // Stack to track our DFS path for backtracking
    struct Move {
        int row, col, num;
    };
    vector<Move> moveStack;

    setColor(11); // cyan: welcome
    cout << "==============================================\n";
    cout << "  INTERACTIVE DFS SUDOKU TUTOR\n";
    cout << "==============================================\n\n";
    cout << "  YOU are the DFS algorithm!\n";
    cout << "  - Enter numbers for each empty cell.\n";
    cout << "  - If your number causes a future dead end,\n";
    cout << "    I will guide you to BACKTRACK.\n";
    cout << "  - Type 0 to skip (I'll tell you the answer).\n\n";
    cout << "  Press Enter to begin...";
    cin.get();

    while (true) {
        // Find next empty cell
        int row = -1, col = -1;
        for (int i = 0; i < N && row == -1; i++)
            for (int j = 0; j < N; j++)
                if (board[i][j] == 0) { row = i; col = j; break; }
        
        if (row == -1) {
            // All cells filled - SOLVED!
            setColor(10); // green: success
            printBoard(board, given);
            cout << "  *** CONGRATULATIONS! PUZZLE SOLVED! ***\n\n";
            cout << "  Total moves made: " << moveStack.size() << "\n";
            cout << "  You successfully walked through DFS!\n\n";
            break;
        }

        // Check if ANY valid number exists for this cell
        int correctNum = findCorrectNumber(board, row, col);

        if (correctNum == -1) {
            // ============ BACKTRACK NEEDED ============
            setColor(12); // red: dead end / backtrack
            printBoard(board, given, row, col);
            cout << "  !!! DEAD END at (" << row << ", " << col << ") !!!\n";
            cout << "  No number from 1-" << N << " can work here.\n";
            cout << "  This means a PREVIOUS choice was wrong.\n\n";

            if (moveStack.empty()) {
                cout << "  ERROR: No moves to undo. Puzzle has no solution.\n";
                break;
            }

            // Find the move we need to undo
            Move lastMove = moveStack.back();
            moveStack.pop_back();

            cout << "  BACKTRACKING: We must undo our last move!\n";
            cout << "  -> Erasing " << lastMove.num << " from (" << lastMove.row << ", " << lastMove.col << ")\n\n";

            board[lastMove.row][lastMove.col] = 0;

            // Now find the next valid number for that cell
            int nextCorrect = -1;
            for (int tryNum = lastMove.num + 1; tryNum <= N; tryNum++) {
                if (isSafe(board, lastMove.row, lastMove.col, tryNum)) {
                    board[lastMove.row][lastMove.col] = tryNum;
                    vector<vector<int>> copy = board;
                    if (canSolve(copy)) {
                        nextCorrect = tryNum;
                        board[lastMove.row][lastMove.col] = 0;
                        break;
                    }
                    board[lastMove.row][lastMove.col] = 0;
                }
            }

            if (nextCorrect != -1) {
                cout << "  GUIDANCE: Now try " << nextCorrect << " at (" << lastMove.row << ", " << lastMove.col << ") instead!\n";
                cout << "  Press Enter to continue...";
                cin.ignore();
                cin.get();
                // Don't auto-place — let the next loop iteration handle it
            } else {
                cout << "  Still stuck! Need to backtrack further...\n";
                cout << "  Press Enter to continue...";
                cin.ignore();
                cin.get();
            }
            continue;
        }

        // ============ ASK USER FOR INPUT ============
        setColor(7); // neutral: awaiting your move
        printBoard(board, given, row, col);
        cout << "  Current cell: (" << row << ", " << col << ") marked as [?]\n";
        cout << "  Valid numbers that don't break rules: ";
        
        bool first = true;
        for (int n = 1; n <= N; n++) {
            if (isSafe(board, row, col, n)) {
                if (!first) cout << ", ";
                cout << n;
                first = false;
            }
        }
        cout << "\n\n";

        cout << "  Enter your choice (1-" << N << ", or 0 for hint): ";
        int userNum;
        cin >> userNum;

        // --- HINT ---
        if (userNum == 0) {
            setColor(11); // cyan: hint
            cout << "\n  HINT: The correct number is " << correctNum << ".\n";
            cout << "  (This is the number DFS would pick that leads to a solution)\n";
            cout << "  Press Enter to auto-place it...";
            cin.ignore();
            cin.get();
            board[row][col] = correctNum;
            moveStack.push_back({row, col, correctNum});
            continue;
        }

        // --- VALIDATION ---
        if (userNum < 1 || userNum > N) {
            cout << "\n  Invalid input. Please enter 1-" << N << ".\n";
            cout << "  Press Enter to try again...";
            cin.ignore();
            cin.get();
            continue;
        }

        // Check for immediate Sudoku rule violation
        if (!isSafe(board, row, col, userNum)) {
            setColor(12); // red: rule violation
            string reason = getConflictReason(board, row, col, userNum);
            cout << "\n  CONFLICT! " << reason << "\n";
            cout << "  You CANNOT place " << userNum << " here.\n";
            cout << "  Press Enter to try again...";
            cin.ignore();
            cin.get();
            continue;
        }

        // Number is safe. But does it lead to a solution?
        board[row][col] = userNum;
        vector<vector<int>> testBoard = board;
        
        if (canSolve(testBoard)) {
            // CORRECT PATH
            setColor(10); // green: correct move
            cout << "\n  CORRECT! " << userNum << " placed at (" << row << ", " << col << ").\n";
            cout << "  This number leads to a valid solution. Moving forward!\n";
            moveStack.push_back({row, col, userNum});
            cout << "  Press Enter to continue...";
            cin.ignore();
            cin.get();
        } else {
            // VALID but leads to DEAD END
            board[row][col] = 0; // undo
            setColor(14); // yellow: valid now, but dead end ahead
            cout << "\n  WATCH OUT! " << userNum << " is technically valid here,\n";
            cout << "  but it will lead to a DEAD END later!\n\n";
            cout << "  In DFS, we would place it, go deeper, hit a wall,\n";
            cout << "  and then BACKTRACK to this exact cell.\n\n";
            cout << "  GUIDANCE: The correct number is " << correctNum << ".\n";
            cout << "  Press Enter to place " << correctNum << " instead...";
            cin.ignore();
            cin.get();
            board[row][col] = correctNum;
            moveStack.push_back({row, col, correctNum});
        }
    }

    return 0;
}
