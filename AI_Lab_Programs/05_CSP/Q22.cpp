/*
 * Problem 22: N-Queens Problem using CSP (Backtracking)
 * Description:
 *   Places N queens on an N x N chessboard such that no two queens attack each
 *   other (same row, same column, or same diagonal).
 *   Variables: Row 0 .. N-1. Domain: Column 0 .. N-1.
 */

#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

bool isSafeQueen(int row, int col, const vector<int>& queenCol) {
    for (int prevRow = 0; prevRow < row; prevRow++) {
        int prevCol = queenCol[prevRow];
        // Column conflict or diagonal conflict
        if (prevCol == col || abs(prevRow - row) == abs(prevCol - col)) {
            return false;
        }
    }
    return true;
}

bool solveNQueensCSP(int row, int n, vector<int>& queenCol) {
    if (row == n) return true;

    for (int col = 0; col < n; col++) {
        if (isSafeQueen(row, col, queenCol)) {
            queenCol[row] = col;
            if (solveNQueensCSP(row + 1, n, queenCol)) return true;
            queenCol[row] = -1;
        }
    }
    return false;
}

int main() {
    cout << "====================================================\n";
    cout << " Q22: N-Queens Problem using CSP\n";
    cout << "====================================================\n";
    cout << "Enter board size N (e.g., 4 or 8; N >= 1): ";

    int n;
    while (!(cin >> n) || n < 1 || n > 20) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Please enter N between 1 and 20: ";
    }

    vector<int> queenCol(n, -1);
    bool solved = solveNQueensCSP(0, n, queenCol);

    cout << "\n--- N-Queens CSP Result (N = " << n << ") ---\n";
    cout << "Valid Solution Found: " << (solved ? "YES" : "NO") << "\n";

    if (solved) {
        cout << "\nVariable Assignments (Row -> Column, 0-based):\n";
        for (int r = 0; r < n; r++) {
            cout << "  Queen_Row_" << r << " = Col " << queenCol[r] << "\n";
        }

        cout << "\nChessboard Representation:\n";
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                cout << (queenCol[r] == c ? "Q " : ". ");
            }
            cout << "\n";
        }
    } else {
        cout << "No valid placement exists for N = " << n << ".\n";
    }

    return 0;
}
