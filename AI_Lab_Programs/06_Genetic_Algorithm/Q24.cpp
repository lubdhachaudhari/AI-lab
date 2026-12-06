// Q24: Optimal Employee-Task Assignment using Genetic Algorithm
#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
using namespace std;

int compat[8][8] = {
    {92,65,70,55,80,60,75,50}, {60,95,72,68,55,85,62,70},
    {58,70,90,75,64,60,82,66}, {75,62,68,94,70,58,65,80},
    {82,55,60,72,96,68,59,64}, {64,80,58,60,70,91,74,62},
    {70,68,84,62,65,72,93,58}, {52,66,61,78,69,64,70,95}
};

int score(const vector<int>& a) {
    int s = 0; for (int i = 0; i < 8; i++) s += compat[i][a[i]]; return s;
}

vector<int> ox(const vector<int>& p1, const vector<int>& p2) {
    int a = rand()%8, b = rand()%8; if (a > b) swap(a, b);
    vector<int> c(8, -1); vector<bool> used(8, false);
    for (int i = a; i <= b; i++) { c[i] = p1[i]; used[p1[i]] = true; }
    int idx = (b + 1) % 8;
    for (int i = 0; i < 8; i++) {
        int g = p2[(b + 1 + i) % 8];
        if (!used[g]) { c[idx] = g; used[g] = true; idx = (idx + 1) % 8; }
    }
    return c;
}

int main() {
    srand(42);
    int gens; cout << "Enter generations (or 1 for 80): "; cin >> gens; if (gens <= 1) gens = 80;
    const int POP = 40;
    vector<vector<int>> pop(POP, {0,1,2,3,4,5,6,7});
    for (auto& p : pop) random_shuffle(p.begin(), p.end());
    vector<int> best = pop[0]; int bestS = score(best);
    cout << "Initial Score: " << bestS << "\n";

    for (int g = 1; g <= gens; g++) {
        vector<int> sc(POP);
        for (int i=0;i<POP;i++) { sc[i]=score(pop[i]); if (sc[i]>bestS) { bestS=sc[i]; best=pop[i]; } }
        if (g % 20 == 0 || g == gens) cout << "Gen " << g << " | Best Productivity: " << bestS << "\n";
        vector<vector<int>> np = {best};
        while ((int)np.size() < POP) {
            int p1 = rand()%POP, p2 = rand()%POP;
            int c1 = rand()%POP, c2 = rand()%POP;
            if (sc[c1] > sc[p1]) p1 = c1; if (sc[c2] > sc[p2]) p2 = c2;
            auto ch = ox(pop[p1], pop[p2]);
            if (rand()%4 == 0) swap(ch[rand()%8], ch[rand()%8]);
            np.push_back(ch);
        }
        pop = np;
    }
    for (int e = 0; e < 8; e++) cout << "Emp " << e+1 << " -> Task " << best[e]+1 << "\n";
    cout << "Max Productivity Score: " << bestS << "\n";
    return 0;
}
