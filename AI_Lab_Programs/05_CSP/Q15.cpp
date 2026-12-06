// Q15: University Classroom Allocation using CSP
#include <iostream>
#include <vector>
using namespace std;

bool solve(int i, int nC, int nR, const vector<int>& sz, const vector<int>& cap, vector<int>& asg, vector<bool>& used) {
    if (i == nC) return true;
    for (int r = 0; r < nR; r++) {
        if (!used[r] && cap[r] >= sz[i]) {
            used[r] = true; asg[i] = r;
            if (solve(i + 1, nC, nR, sz, cap, asg, used)) return true;
            used[r] = false;
        }
    }
    return false;
}

int main() {
    int mode;
    cout << "Classroom CSP (1=5 Rooms & 6 Courses, 2=5 Rooms & 5 Courses): ";
    if (!(cin >> mode) || (mode != 1 && mode != 2)) { cout << "Invalid.\n"; return 1; }

    vector<int> cap = {40, 50, 60, 70, 80};
    vector<int> sz = (mode == 1) ? vector<int>{35, 45, 55, 65, 75, 30} : vector<int>{35, 45, 55, 65, 75};
    int nC = sz.size(), nR = cap.size();
    vector<int> asg(nC, -1); vector<bool> used(nR, false);

    bool ok = solve(0, nC, nR, sz, cap, asg, used);
    cout << "Valid Solution Found: " << (ok ? "YES" : "NO") << "\n";
    if (ok) for (int i = 0; i < nC; i++) cout << "Course " << i+1 << " (" << sz[i] << ") -> Room " << asg[i]+1 << " (cap " << cap[asg[i]] << ")\n";
    else cout << "Unsatisfiable: " << nC << " simultaneous courses cannot fit uniquely in " << nR << " rooms.\n";
    return 0;
}
