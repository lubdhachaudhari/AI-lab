// Q16: Hospital Employee Shift Scheduling using CSP
#include <iostream>
using namespace std;

string emp[6] = {"Alice", "Bob", "Clara", "David", "Eva", "Frank"};
string sh[3] = {"Morning", "Afternoon", "Night"};
bool avail[6][3] = {{1,1,0},{1,0,1},{0,1,1},{1,1,1},{0,1,0},{1,0,1}};
int minReq[3] = {2, 2, 2}, asg[6], cnt[3] = {0};

bool solve(int i) {
    if (i == 6) return cnt[0]>=minReq[0] && cnt[1]>=minReq[1] && cnt[2]>=minReq[2];
    for (int s = 0; s < 3; s++) {
        if (avail[i][s]) {
            asg[i] = s; cnt[s]++;
            if (solve(i + 1)) return true;
            cnt[s]--;
        }
    }
    return false;
}

int main() {
    int dummy; cout << "Press 1 to run Employee Shift CSP: "; cin >> dummy;
    bool ok = solve(0);
    cout << "Valid Solution Found: " << (ok ? "YES" : "NO") << "\n";
    if (ok) for (int i = 0; i < 6; i++) cout << emp[i] << " -> " << sh[asg[i]] << "\n";
    return 0;
}
