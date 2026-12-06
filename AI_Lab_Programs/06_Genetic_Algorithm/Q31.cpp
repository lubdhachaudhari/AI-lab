// Q31: Network Routing Optimization using Genetic Algorithm (10 Routers)
#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
using namespace std;

int w[10][10] = {0};

vector<int> randPath(int s, int d) {
    for (int t = 0; t < 40; t++) {
        vector<int> p = {s}; vector<bool> vis(10, false); vis[s] = true; int u = s;
        while (u != d) {
            vector<int> nb; for (int v=0; v<10; v++) if (w[u][v] && !vis[v]) nb.push_back(v);
            if (nb.empty()) break;
            u = nb[rand()%nb.size()]; vis[u] = true; p.push_back(u);
        }
        if (u == d) return p;
    }
    return {s, d};
}

int pathCost(const vector<int>& p) {
    int c = 0;
    for (size_t i = 0; i + 1 < p.size(); i++) {
        if (!w[p[i]][p[i+1]]) return 99999;
        c += w[p[i]][p[i+1]];
    }
    return c;
}

int main() {
    srand(42);
    auto link = [&](int u, int v, int c) { w[u][v] = w[v][u] = c; };
    link(0,1,4); link(0,2,3); link(0,3,7); link(1,4,5); link(1,5,8); link(2,4,6); link(2,6,4);
    link(3,6,3); link(3,7,6); link(4,8,5); link(5,8,2); link(5,9,7); link(6,7,2); link(6,8,6);
    link(7,9,5); link(8,9,3);

    int dummy; cout << "Press 1 to run Network Routing GA (R0 -> R9): "; cin >> dummy;
    const int POP = 35;
    vector<vector<int>> pop(POP);
    for (int i=0; i<POP; i++) pop[i] = randPath(0, 9);
    vector<int> best = pop[0]; int bestC = pathCost(best);
    cout << "Initial Cost: " << bestC << "\n";

    for (int g = 1; g <= 40; g++) {
        vector<int> cs(POP);
        for (int i=0; i<POP; i++) { cs[i]=pathCost(pop[i]); if (cs[i]<bestC) { bestC=cs[i]; best=pop[i]; } }
        if (g % 10 == 0) cout << "Gen " << g << " | Best Cost: " << bestC << "\n";
        vector<vector<int>> np = {best};
        while ((int)np.size() < POP) {
            int p1 = rand()%POP; if (cs[rand()%POP] < cs[p1]) p1 = rand()%POP;
            vector<int> ch = pop[p1];
            if (rand()%3 == 0 && ch.size() > 2) {
                int cut = 1 + rand() % (ch.size() - 2);
                vector<int> tail = randPath(ch[cut], 9), m(ch.begin(), ch.begin()+cut);
                bool ok = true;
                for (int x : tail) { if (find(m.begin(), m.end(), x) != m.end()) ok = false; m.push_back(x); }
                if (ok && pathCost(m) < 99999) ch = m;
            }
            np.push_back(ch);
        }
        pop = np;
    }
    cout << "Best Route: "; for (size_t i=0; i<best.size(); i++) cout << "R" << best[i] << (i+1<best.size()?" -> ":"");
    cout << "\nMinimum Cost: " << bestC << "\n";
    return 0;
}
