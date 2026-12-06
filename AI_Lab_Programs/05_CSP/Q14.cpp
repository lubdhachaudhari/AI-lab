// Q14: Examination Timetable Scheduling using CSP (5 Subjects, 3 Days x 4 Slots)
#include <iostream>
using namespace std;

string subj[5] = {"AI", "CN", "DBMS", "OS", "ML"};
int conf[5][5] = {{0,1,1,0,1},{1,0,1,0,0},{1,1,0,1,0},{0,0,1,0,1},{1,0,0,1,0}};
int slot[5];

bool solve(int i) {
    if (i == 5) return true;
    for (int s = 0; s < 12; s++) {
        bool ok = true;
        for (int j = 0; j < i; j++) if (conf[i][j] && slot[j] == s) ok = false;
        if (ok) { slot[i] = s; if (solve(i + 1)) return true; }
    }
    return false;
}

int main() {
    int dummy; cout << "Press 1 to solve Exam Timetable CSP: "; cin >> dummy;
    bool ok = solve(0);
    cout << "Valid Solution Found: " << (ok ? "YES" : "NO") << "\n";
    if (ok) for (int i = 0; i < 5; i++)
        cout << subj[i] << " -> Day " << (slot[i]/4 + 1) << ", Slot " << (slot[i]%4 + 1) << "\n";
    return 0;
}
