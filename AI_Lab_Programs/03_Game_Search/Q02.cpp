// Q02: Connect-3 Game on 4x4 Grid using Minimax
#include <iostream>
#include <algorithm>
using namespace std;

char b[4][4];

void printBoard() {
    cout << "\n1 2 3 4\n";
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) cout << b[r][c] << " ";
        cout << "\n";
    }
}

bool win(char p) {
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++) {
            if (c <= 1 && b[r][c]==p && b[r][c+1]==p && b[r][c+2]==p) return true;
            if (r <= 1 && b[r][c]==p && b[r+1][c]==p && b[r+2][c]==p) return true;
            if (r <= 1 && c <= 1 && b[r][c]==p && b[r+1][c+1]==p && b[r+2][c+2]==p) return true;
            if (r <= 1 && c >= 2 && b[r][c]==p && b[r+1][c-1]==p && b[r+2][c-2]==p) return true;
        }
    return false;
}

int dropRow(int c) {
    for (int r = 3; r >= 0; r--) if (b[r][c] == '.') return r;
    return -1;
}

bool full() {
    for (int c = 0; c < 4; c++) if (b[0][c] == '.') return false;
    return true;
}

int minimax(int d, bool isMax, int alpha, int beta) {
    if (win('X')) return 100 - d;
    if (win('O')) return -100 + d;
    if (full() || d == 6) return 0;
    int best = isMax ? -1000 : 1000;
    for (int c = 0; c < 4; c++) {
        int r = dropRow(c);
        if (r == -1) continue;
        b[r][c] = isMax ? 'X' : 'O';
        int v = minimax(d + 1, !isMax, alpha, beta);
        b[r][c] = '.';
        if (isMax) { best = max(best, v); alpha = max(alpha, best); }
        else { best = min(best, v); beta = min(beta, best); }
        if (beta <= alpha) break;
    }
    return best;
}

int bestMove(char p) {
    bool isMax = (p == 'X');
    int col = -1, best = isMax ? -1000 : 1000;
    for (int c = 0; c < 4; c++) {
        int r = dropRow(c);
        if (r == -1) continue;
        b[r][c] = p;
        int v = minimax(0, !isMax, -1000, 1000);
        b[r][c] = '.';
        if ((isMax && v > best) || (!isMax && v < best)) { best = v; col = c; }
    }
    return col;
}

int main() {
    for (int r = 0; r < 4; r++) for (int c = 0; c < 4; c++) b[r][c] = '.';
    int mode;
    cout << "Connect-3 (1=Human vs AI, 2=AI vs AI Demo): ";
    if (!(cin >> mode) || (mode != 1 && mode != 2)) { cout << "Invalid.\n"; return 1; }

    char turn = 'X';
    printBoard();
    while (true) {
        int c;
        if (mode == 1 && turn == 'X') {
            cout << "Player X column (1-4): ";
            if (!(cin >> c) || c < 1 || c > 4 || dropRow(c - 1) == -1) { cout << "Invalid move.\n"; return 1; }
            c--;
        } else {
            c = bestMove(turn);
            cout << "AI (" << turn << ") drops in column " << (c + 1) << "\n";
        }
        b[dropRow(c)][c] = turn;
        printBoard();
        if (win(turn)) { cout << "Winner: Player " << turn << "\n"; break; }
        if (full()) { cout << "Result: Draw!\n"; break; }
        turn = (turn == 'X') ? 'O' : 'X';
    }
    return 0;
}
