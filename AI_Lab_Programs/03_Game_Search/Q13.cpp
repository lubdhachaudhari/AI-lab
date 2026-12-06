// Q13: Tic-Tac-Toe (Human 'X' vs AI Minimax 'O')
#include <iostream>
#include <algorithm>
using namespace std;

char b[9] = {' ',' ',' ',' ',' ',' ',' ',' ',' '};

void printBoard() {
    for (int i = 0; i < 9; i++) {
        cout << " " << (b[i] == ' ' ? char('1' + i) : b[i]) << " ";
        cout << (i % 3 != 2 ? "|" : (i != 8 ? "\n---+---+---\n" : "\n\n"));
    }
}

char winner() {
    int L[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
    for (auto& x : L) if (b[x[0]] != ' ' && b[x[0]] == b[x[1]] && b[x[1]] == b[x[2]]) return b[x[0]];
    return ' ';
}

bool movesLeft() { for (char c : b) if (c == ' ') return true; return false; }

int minimax(int d, bool isMax) {
    char w = winner();
    if (w == 'O') return 10 - d;
    if (w == 'X') return -10 + d;
    if (!movesLeft()) return 0;
    int best = isMax ? -100 : 100;
    for (int i = 0; i < 9; i++) if (b[i] == ' ') {
        b[i] = isMax ? 'O' : 'X';
        best = isMax ? max(best, minimax(d+1, false)) : min(best, minimax(d+1, true));
        b[i] = ' ';
    }
    return best;
}

int main() {
    printBoard();
    while (true) {
        int pos;
        cout << "Your move X (1-9): ";
        while (!(cin >> pos) || pos < 1 || pos > 9 || b[pos-1] != ' ') {
            if (cin.eof()) return 0;
            cin.clear(); cin.ignore(10000, '\n');
            cout << "Invalid or occupied. Enter 1-9: ";
        }
        b[pos-1] = 'X'; printBoard();
        if (winner() == 'X') { cout << "Winner: Human (X)\n"; break; }
        if (!movesLeft()) { cout << "Result: Draw!\n"; break; }

        int best = -100, mv = -1;
        for (int i = 0; i < 9; i++) if (b[i] == ' ') {
            b[i] = 'O'; int v = minimax(0, false); b[i] = ' ';
            if (v > best) { best = v; mv = i; }
        }
        b[mv] = 'O';
        cout << "AI (O) picks cell " << (mv + 1) << "\n";
        printBoard();
        if (winner() == 'O') { cout << "Winner: AI Agent (O)\n"; break; }
        if (!movesLeft()) { cout << "Result: Draw!\n"; break; }
    }
    return 0;
}
