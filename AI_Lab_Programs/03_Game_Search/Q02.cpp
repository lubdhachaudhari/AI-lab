/*
 * Problem 2: Connect-3 Game on a 4x4 Vertical Grid using Minimax
 * Description:
 *   Two-player deterministic, zero-sum, turn-based game on a 4x4 grid.
 *   Player 1 (MAX, 'X') and Player 2 (MIN, 'O') drop pieces into columns 1..4.
 *   A piece falls to the lowest empty row in the chosen column.
 *   First player to align 3 pieces horizontally, vertically, or diagonally wins.
 *   All 16 cells full with no winner is a draw.
 */

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int ROWS = 4;
const int COLS = 4;

void printBoard(const vector<vector<char>>& board) {
    cout << "\n  1   2   3   4\n";
    cout << "+---+---+---+---+\n";
    for (int r = 0; r < ROWS; r++) {
        cout << "| ";
        for (int c = 0; c < COLS; c++) {
            cout << board[r][c] << " | ";
        }
        cout << "\n+---+---+---+---+\n";
    }
}

// Check if player ('X' or 'O') has 3 in a row
bool checkWin(const vector<vector<char>>& b, char p) {
    // Horizontal
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c <= COLS - 3; c++) {
            if (b[r][c] == p && b[r][c + 1] == p && b[r][c + 2] == p) return true;
        }
    }
    // Vertical
    for (int c = 0; c < COLS; c++) {
        for (int r = 0; r <= ROWS - 3; r++) {
            if (b[r][c] == p && b[r + 1][c] == p && b[r + 2][c] == p) return true;
        }
    }
    // Diagonal down-right
    for (int r = 0; r <= ROWS - 3; r++) {
        for (int c = 0; c <= COLS - 3; c++) {
            if (b[r][c] == p && b[r + 1][c + 1] == p && b[r + 2][c + 2] == p) return true;
        }
    }
    // Diagonal down-left
    for (int r = 0; r <= ROWS - 3; r++) {
        for (int c = 2; c < COLS; c++) {
            if (b[r][c] == p && b[r + 1][c - 1] == p && b[r + 2][c - 2] == p) return true;
        }
    }
    return false;
}

bool isBoardFull(const vector<vector<char>>& b) {
    for (int c = 0; c < COLS; c++) {
        if (b[0][c] == '.') return false;
    }
    return true;
}

int getLowestEmptyRow(const vector<vector<char>>& b, int col) {
    for (int r = ROWS - 1; r >= 0; r--) {
        if (b[r][col] == '.') return r;
    }
    return -1;
}

// Heuristic evaluation when depth limit is reached
int evaluateHeuristic(const vector<vector<char>>& b) {
    int score = 0;
    // Prefer center columns
    for (int r = 0; r < ROWS; r++) {
        if (b[r][1] == 'X') score += 2;
        if (b[r][2] == 'X') score += 2;
        if (b[r][1] == 'O') score -= 2;
        if (b[r][2] == 'O') score -= 2;
    }
    return score;
}

// Minimax with Alpha-Beta Pruning ('X' = MAX, 'O' = MIN)
int minimax(vector<vector<char>>& b, int depth, int maxDepth, bool isMax, int alpha, int beta) {
    if (checkWin(b, 'X')) return 1000 - depth;
    if (checkWin(b, 'O')) return -1000 + depth;
    if (isBoardFull(b)) return 0;
    if (depth >= maxDepth) return evaluateHeuristic(b);

    if (isMax) {
        int best = -100000;
        for (int c = 0; c < COLS; c++) {
            int r = getLowestEmptyRow(b, c);
            if (r != -1) {
                b[r][c] = 'X';
                int val = minimax(b, depth + 1, maxDepth, false, alpha, beta);
                b[r][c] = '.';
                best = max(best, val);
                alpha = max(alpha, best);
                if (beta <= alpha) break;
            }
        }
        return best;
    } else {
        int best = 100000;
        for (int c = 0; c < COLS; c++) {
            int r = getLowestEmptyRow(b, c);
            if (r != -1) {
                b[r][c] = 'O';
                int val = minimax(b, depth + 1, maxDepth, true, alpha, beta);
                b[r][c] = '.';
                best = min(best, val);
                beta = min(beta, best);
                if (beta <= alpha) break;
            }
        }
        return best;
    }
}

int chooseBestMove(vector<vector<char>>& b, char player) {
    bool isMax = (player == 'X');
    int bestCol = -1;
    int bestVal = isMax ? -100000 : 100000;
    const int MAX_DEPTH = 7;

    for (int c = 0; c < COLS; c++) {
        int r = getLowestEmptyRow(b, c);
        if (r != -1) {
            b[r][c] = player;
            int val = minimax(b, 0, MAX_DEPTH, !isMax, -100000, 100000);
            b[r][c] = '.';
            if ((isMax && val > bestVal) || (!isMax && val < bestVal)) {
                bestVal = val;
                bestCol = c;
            }
        }
    }
    return bestCol;
}

int main() {
    cout << "====================================================\n";
    cout << " Q02: Connect-3 (4x4 Grid) using Minimax\n";
    cout << "====================================================\n";
    cout << "1. Play Human ('X' - MAX) vs AI ('O' - MIN)\n";
    cout << "2. Watch AI ('X' - MAX) vs AI ('O' - MIN) Demo\n";
    cout << "Enter choice (1 or 2): ";

    int mode;
    while (!(cin >> mode) || (mode != 1 && mode != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    vector<vector<char>> board(ROWS, vector<char>(COLS, '.'));
    char turn = 'X';

    printBoard(board);

    while (true) {
        int col = -1;
        if (mode == 1 && turn == 'X') {
            cout << "Player X (Human), choose column (1-4): ";
            while (!(cin >> col) || col < 1 || col > 4 || getLowestEmptyRow(board, col - 1) == -1) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid or full column. Choose 1-4: ";
            }
            col -= 1;
        } else {
            col = chooseBestMove(board, turn);
            cout << "Player " << turn << " (AI Minimax) selects column: " << (col + 1) << "\n";
        }

        int row = getLowestEmptyRow(board, col);
        board[row][col] = turn;
        printBoard(board);

        if (checkWin(board, turn)) {
            cout << "Result: Player " << turn << " wins the Connect-3 game!\n";
            break;
        }
        if (isBoardFull(board)) {
            cout << "Result: Game ended in a DRAW (all 16 cells filled).\n";
            break;
        }

        turn = (turn == 'X') ? 'O' : 'X';
    }

    return 0;
}
