// Q17: Map Coloring (7 Neighboring States, 4 Colors) using CSP
#include <iostream>
using namespace std;

string states[7] = {"WA","NT","SA","QLD","NSW","VIC","TAS"};
string colors[4] = {"Red","Green","Blue","Yellow"};
int adj[7][7] = {
    {0,1,1,0,0,0,0},{1,0,1,1,0,0,0},{1,1,0,1,1,1,0},
    {0,1,1,0,1,0,0},{0,0,1,1,0,1,0},{0,0,1,0,1,0,1},{0,0,0,0,0,1,0}
};
int col[7];

bool solve(int s) {
    if (s == 7) return true;
    for (int c = 0; c < 4; c++) {
        bool ok = true;
        for (int j = 0; j < s; j++) if (adj[s][j] && col[j] == c) ok = false;
        if (ok) { col[s] = c; if (solve(s + 1)) return true; }
    }
    return false;
}

int main() {
    int dummy; cout << "Press 1 to solve Map Coloring CSP: "; cin >> dummy;
    bool ok = solve(0);
    cout << "Valid Solution Found: " << (ok ? "YES" : "NO") << "\n";
    if (ok) for (int i = 0; i < 7; i++) cout << states[i] << " -> " << colors[col[i]] << "\n";
    return 0;
}
