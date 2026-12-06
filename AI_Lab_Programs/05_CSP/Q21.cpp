// Q21: Student Project Group Allocation using CSP
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Group { string name; vector<string> mem, skills; };
bool hasSkills(const vector<string>& gs, const vector<string>& req) {
    for (auto& r : req) if (find(gs.begin(), gs.end(), r) == gs.end()) return false;
    return true;
}
bool sharesStudent(const Group& a, const Group& b) {
    for (auto& m : a.mem) if (find(b.mem.begin(), b.mem.end(), m) != b.mem.end()) return true;
    return false;
}

int main() {
    int dummy; cout << "Press 1 to solve Project Allocation CSP: "; cin >> dummy;
    vector<string> proj = {"AI_Bot", "Cloud_Sim", "IoT_Grid"};
    vector<vector<string>> req = {{"Python","NLP"}, {"Cpp","Cloud"}, {"Embedded","Net"}};
    vector<Group> grp = {
        {"Alpha", {"Amit","Bina"}, {"Python","NLP"}},
        {"Beta",  {"Amit","Chetan"}, {"Cpp","Cloud"}},
        {"Gamma", {"Deepa","Eshan"}, {"Cpp","Cloud"}},
        {"Delta", {"Farah","Gaurav"}, {"Embedded","Net"}}
    };

    int asg[3] = {-1,-1,-1};
    auto solve = [&](auto& self, int p) -> bool {
        if (p == 3) return true;
        for (int g = 0; g < (int)grp.size(); g++) {
            if (!hasSkills(grp[g].skills, req[p])) continue;
            bool clash = false;
            for (int prev = 0; prev < p; prev++) if (sharesStudent(grp[asg[prev]], grp[g])) clash = true;
            if (!clash) { asg[p] = g; if (self(self, p + 1)) return true; }
        }
        return false;
    };

    bool ok = solve(solve, 0);
    cout << "Valid Solution Found: " << (ok ? "YES" : "NO") << "\n";
    if (ok) for (int p = 0; p < 3; p++) cout << proj[p] << " -> Group " << grp[asg[p]].name << "\n";
    return 0;
}
