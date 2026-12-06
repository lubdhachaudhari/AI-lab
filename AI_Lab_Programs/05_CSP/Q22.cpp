// Q22: N-Queens Problem using CSP (Backtracking)
#include <iostream>
#include <vector>
#include <cmath>
using namespace std;

bool solve(int r, int n, vector<int>& col) {
    if (r == n) return true;
    for (int c = 0; c < n; c++) {
        bool safe = true;
        for (int pr = 0; pr < r; pr++)
            if (col[pr] == c || abs(pr - r) == abs(col[pr] - c)) safe = false;
        if (safe) { col[r] = c; if (solve(r + 1, n, col)) return true; }
    }
    return false;
}

int main() {
    int n;
    cout << "Enter N for N-Queens (1-15): ";
    if (!(cin >> n) || n < 1 || n > 15) { cout << "Invalid.\n"; return 1; }
    vector<int> col(n, -1);
    bool ok = solve(0, n, col);
    cout << "Valid Solution Found: " << (ok ? "YES" : "NO") << "\n";
    if (ok) {
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) cout << (col[r] == c ? "Q " : ". ");
            cout << "\n";
        }
    }
    return 0;
}
