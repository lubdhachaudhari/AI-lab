// Q19: Manufacturing Job Scheduling using CSP
#include <iostream>
using namespace std;

int job[6] = {1, 1, 2, 2, 3, 3}, ord[6] = {1, 2, 1, 2, 1, 2};
int mach[6] = {0, 1, 1, 0, 0, 2}, dur[6] = {3, 2, 4, 2, 2, 3};
int st[6], horizon = 12;

bool solve(int i) {
    if (i == 6) return true;
    int earliest = 0;
    for (int j = 0; j < i; j++)
        if (job[j] == job[i] && ord[j] < ord[i]) earliest = max(earliest, st[j] + dur[j]);
    for (int t = earliest; t + dur[i] <= horizon; t++) {
        bool clash = false;
        for (int j = 0; j < i; j++)
            if (mach[j] == mach[i] && !(t + dur[i] <= st[j] || st[j] + dur[j] <= t)) clash = true;
        if (!clash) { st[i] = t; if (solve(i + 1)) return true; }
    }
    return false;
}

int main() {
    cout << "Enter max schedule horizon (e.g. 12): ";
    if (!(cin >> horizon) || horizon < 1) { cout << "Invalid.\n"; return 1; }
    bool ok = solve(0);
    cout << "Valid Solution Found: " << (ok ? "YES" : "NO") << "\n";
    if (ok) for (int i = 0; i < 6; i++)
        cout << "Job" << job[i] << "_Op" << ord[i] << " (M" << mach[i]+1 << ") -> [" << st[i] << "," << st[i]+dur[i] << "]\n";
    return 0;
}
