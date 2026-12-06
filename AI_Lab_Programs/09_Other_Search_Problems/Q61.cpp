// Q61: College Timetable Generator using BFS State-Space Search
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct State { int idx; vector<pair<int,int>> asg; };

int main() {
    string c[5]={"AI","CN","DBMS","OS","ML"}, fac[5]={"A","B","A","C","B"}, grp[5]={"G1","G1","G2","G2","G3"};
    int slots=4, rooms=3, dummy;
    cout << "Press 1 to generate timetable via BFS Search (4 slots, 3 rooms): "; cin >> dummy;

    queue<State> q; q.push({0, {}});
    vector<pair<int,int>> sol; bool found = false; int states = 0;
    while (!q.empty()) {
        State cur = q.front(); q.pop(); states++;
        if (cur.idx == 5) { sol = cur.asg; found = true; break; }
        int i = cur.idx;
        for (int s=0; s<slots; s++) for (int r=0; r<rooms; r++) {
            bool clash = false;
            for (int p=0; p<i; p++) if (cur.asg[p].first == s)
                if (cur.asg[p].second==r || fac[p]==fac[i] || grp[p]==grp[i]) clash = true;
            if (!clash) { State nxt = cur; nxt.idx++; nxt.asg.push_back({s, r}); q.push(nxt); }
        }
    }
    cout << "States Explored: " << states << " | Valid Timetable: " << (found?"YES":"NO") << "\n";
    if (found) for (int i=0;i<5;i++) cout << c[i] << " (Fac " << fac[i] << ", " << grp[i] << ") -> Slot " << sol[i].first+1 << ", Room R" << sol[i].second+1 << "\n";
    return 0;
}
