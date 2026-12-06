// Q20: Logistics Delivery Assignment using CSP (5 Vehicles, 10 Locations)
#include <iostream>
using namespace std;

int vCap[5] = {60, 70, 90, 80, 65}, vWin[5] = {0, 1, 2, 0, 2}, used[5] = {0};
int lLoad[10] = {20,25,30,15,35,20,25,30,20,25};
int lWin[10]  = {0, 0, 1, 2, 0, 1, 2, 0, 1, 2}; // 0=AM, 1=PM, 2=Any
int asg[10];

bool solve(int i) {
    if (i == 10) return true;
    for (int v = 0; v < 5; v++) {
        if (used[v] + lLoad[i] > vCap[v]) continue;
        if (lWin[i] != 2 && vWin[v] != 2 && lWin[i] != vWin[v]) continue;
        asg[i] = v; used[v] += lLoad[i];
        if (solve(i + 1)) return true;
        used[v] -= lLoad[i];
    }
    return false;
}

int main() {
    int dummy; cout << "Press 1 to solve Delivery CSP: "; cin >> dummy;
    bool ok = solve(0);
    cout << "Valid Solution Found: " << (ok ? "YES" : "NO") << "\n";
    if (ok) for (int i = 0; i < 10; i++) cout << "Loc_" << i+1 << " -> Vehicle_" << asg[i]+1 << "\n";
    return 0;
}
