// Q27: Manufacturing Makespan Optimization using Genetic Algorithm (5 Products, 3 Machines)
#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
using namespace std;

int mach[5][3]={{0,1,2},{1,0,2},{2,1,0},{0,2,1},{1,2,0}};
int dur[5][3] ={{4,3,5},{5,2,4},{3,6,3},{6,2,4},{4,5,3}};
int mAvail[3] = {0, 2, 1};

int makespan(const vector<int>& ch) {
    int op[5]={0}, pR[5]={0}, mF[3]={mAvail[0],mAvail[1],mAvail[2]}, mk=0;
    for (int p : ch) {
        int o = op[p]++, m = mach[p][o], st = max(pR[p], mF[m]), fn = st + dur[p][o];
        pR[p] = mF[m] = fn; mk = max(mk, fn);
    }
    return mk;
}

vector<int> ppx(vector<int> a, vector<int> b) {
    vector<int> c;
    while (!a.empty()) {
        int g = (rand()%2) ? a.front() : b.front();
        c.push_back(g);
        a.erase(find(a.begin(), a.end(), g));
        b.erase(find(b.begin(), b.end(), g));
    }
    return c;
}

int main() {
    srand(42);
    int gens; cout << "Enter generations (or 1 for 60): "; cin >> gens; if (gens <= 1) gens = 60;
    vector<int> base; for (int p=0;p<5;p++) for (int k=0;k<3;k++) base.push_back(p);
    const int POP = 40;
    vector<vector<int>> pop(POP, base);
    for (auto& p : pop) random_shuffle(p.begin(), p.end());
    vector<int> best = pop[0]; int bestMk = makespan(best);
    cout << "Initial Makespan: " << bestMk << "\n";

    for (int g = 1; g <= gens; g++) {
        vector<int> mks(POP);
        for (int i=0;i<POP;i++) { mks[i]=makespan(pop[i]); if (mks[i]<bestMk) { bestMk=mks[i]; best=pop[i]; } }
        if (g % 15 == 0 || g == gens) cout << "Gen " << g << " | Best Makespan: " << bestMk << "\n";
        vector<vector<int>> np = {best};
        while ((int)np.size() < POP) {
            int p1 = rand()%POP, p2 = rand()%POP;
            if (mks[rand()%POP] < mks[p1]) p1 = rand()%POP;
            auto ch = ppx(pop[p1], pop[p2]);
            if (rand()%4 == 0) swap(ch[rand()%15], ch[rand()%15]);
            np.push_back(ch);
        }
        pop = np;
    }
    cout << "Minimum Makespan: " << bestMk << " units\n";
    return 0;
}
