/*
 * Problem 13: Intelligent Tic-Tac-Toe Game using Minimax Algorithm
 * Description:
 *   Human player ('X') competes against an AI agent ('O') on a 3x3 board.
 *   The AI agent uses the Minimax algorithm to choose the optimal move.
 *   Displays the game board after each turn, the AI's selected move, and the winner.
 */

#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void printBoard(const vector<char>& b) {
    cout << "\n";
    for (int i = 0; i < 9; i++) {
        char c = (b[i] == ' ') ? char('1' + i) : b[i];
        cout << " " << c << " ";
        if (i % 3 != 2) cout << "|";
        else if (i != 8) cout << "\n---+---+---\n";
    }
    cout << "\n\n";
}

char checkWinner(const vector<char>& b) {
    int lines[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
        {0, 4, 8}, {2, 4, 6}
    };
    for (int i = 0; i < 8; i++) {
        char a = b[lines[i][0]];
        if (a != ' ' && a == b[lines[i][1]] && a == b[lines[i][2]]) {
            return a;
        }
    }
    return ' ';
}

bool isMovesLeft(const vector<char>& b) {
    for (int i = 0; i < 9; i++) {
        if (b[i] == ' ') return true;
    }
    return false;
}

// Minimax: AI ('O') is MAX, Human ('X') is MIN
int minimax(vector<char>& b, int depth, bool isMax) {
    char winner = checkWinner(b);
    if (winner == 'O') return 10 - depth;
    if (winner == 'X') return -10 + depth;
    if (!isMovesLeft(b)) return 0;

    if (isMax) {
        int best = -1000;
        for (int i = 0; i < 9; i++) {
            if (b[i] == ' ') {
                b[i] = 'O';
                best = max(best, minimax(b, depth + 1, false));
                b[i] = ' ';
            }
        }
        return best;
    } else {
        int best = 1000;
        for (int i = 0; i < 9; i++) {
            if (b[i] == ' ') {
                b[i] = 'X';
                best = min(best, minimax(b, depth + 1, true));
                b[i] = ' ';
            }
        }
        return best;
    }
}

int findBestMove(vector<char>& b) {
    int bestVal = -1000;
    int bestMove = -1;
    for (int i = 0; i < 9; i++) {
        if (b[i] == ' ') {
            b[i] = 'O';
            int moveVal = minimax(b, 0, false);
            b[i] = ' ';
            if (moveVal > bestVal) {
                bestVal = moveVal;
                bestMove = i;
            }
        }
    }
    return bestMove;
}

int main() {
    cout << "====================================================\n";
    cout << " Q13: Tic-Tac-Toe (Human 'X' vs AI Minimax 'O')\n";
    cout << "====================================================\n";

    vector<char> board(9, ' ');
    printBoard(board);

    while (true) {
        // Human turn
        int pos;
        cout << "Your turn (X). Enter cell number (1-9): ";
        while (!(cin >> pos) || pos < 1 || pos > 9 || board[pos - 1] != ' ') {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid or occupied cell. Enter 1-9: ";
        }
        board[pos - 1] = 'X';
        printBoard(board);

        if (checkWinner(board) == 'X') {
            cout << "Winner: Human ('X') wins!\n";
            break;
        }
        if (!isMovesLeft(board)) {
            cout << "Result: The game is a DRAW!\n";
            break;
        }

        // AI turn
        int aiMove = findBestMove(board);
        board[aiMove] = 'O';
        cout << "AI ('O') selects cell: " << (aiMove + 1) << "\n";
        printBoard(board);

        if (checkWinner(board) == 'O') {
            cout << "Winner: AI Agent ('O') wins!\n";
            break;
        }
        if (!isMovesLeft(board)) {
            cout << "Result: The game is a DRAW!\n";
            break;
        }
    }

    return 0;
}
