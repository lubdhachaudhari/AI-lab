// Q62: College Timetable Generator using CSP Backtracking
#include <iostream>
using namespace std;

string c[5]={"AI","CN","DBMS","OS","ML"}, fac[5]={"A","B","A","C","B"}, grp[5]={"G1","G1","G2","G2","G3"};
int asgS[5], asgR[5], slots=4, rooms=3;

bool solveCSP(int i) {
    if (i == 5) return true;
    for (int s=0; s<slots; s++) for (int r=0; r<rooms; r++) {
        bool ok = true;
        for (int p=0; p<i; p++) if (asgS[p] == s)
            if (asgR[p]==r || fac[p]==fac[i] || grp[p]==grp[i]) ok = false;
        if (ok) { asgS[i]=s; asgR[i]=r; if (solveCSP(i + 1)) return true; }
    }
    return false;
}

int main() {
    int dummy; cout << "Press 1 to generate timetable via CSP (4 slots, 3 rooms): "; cin >> dummy;
    bool ok = solveCSP(0);
    cout << "Valid Solution Found: " << (ok ? "YES" : "NO") << "\n";
    if (ok) for (int i=0;i<5;i++) cout << "Var[" << c[i] << "] = Slot " << asgS[i]+1 << ", Room R" << asgR[i]+1 << "\n";
    return 0;
}
