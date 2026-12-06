// Q18: Airline Crew Assignment using CSP
#include <iostream>
using namespace std;

string pilot[3] = {"P_Arjun(Intl)", "P_Meera(Dom)", "P_Rohan(Intl)"};
string cabin[3] = {"C_Sana(Intl)", "C_Vikram(Dom)", "C_Neha(Intl)"};
bool pIntl[3] = {1, 0, 1}, cIntl[3] = {1, 0, 1};
int pMax[3] = {10, 8, 9}, cMax[3] = {10, 8, 9};

int fStart[4] = {8, 10, 14, 15}, fEnd[4] = {12, 13, 18, 18};
bool fIntl[4] = {1, 0, 1, 0};
int asgP[4], asgC[4], pHrs[3] = {0}, cHrs[3] = {0};

bool solve(int f) {
    if (f == 4) return true;
    int dur = fEnd[f] - fStart[f];
    for (int p = 0; p < 3; p++) {
        if ((fIntl[f] && !pIntl[p]) || pHrs[p] + dur > pMax[p]) continue;
        for (int c = 0; c < 3; c++) {
            if ((fIntl[f] && !cIntl[c]) || cHrs[c] + dur > cMax[c]) continue;
            bool clash = false;
            for (int prev = 0; prev < f; prev++) {
                if (!(fEnd[f] <= fStart[prev] || fEnd[prev] <= fStart[f]))
                    if (asgP[prev] == p || asgC[prev] == c) clash = true;
            }
            if (clash) continue;
            asgP[f] = p; asgC[f] = c; pHrs[p] += dur; cHrs[c] += dur;
            if (solve(f + 1)) return true;
            pHrs[p] -= dur; cHrs[c] -= dur;
        }
    }
    return false;
}

int main() {
    int dummy; cout << "Press 1 to solve Airline Crew CSP: "; cin >> dummy;
    bool ok = solve(0);
    cout << "Valid Solution Found: " << (ok ? "YES" : "NO") << "\n";
    if (ok) for (int f = 0; f < 4; f++)
        cout << "Flight AI-" << (f+1)*100 << " -> " << pilot[asgP[f]] << ", " << cabin[asgC[f]] << "\n";
    return 0;
}
