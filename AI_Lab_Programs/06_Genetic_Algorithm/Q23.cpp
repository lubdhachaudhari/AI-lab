// Q23: Logistics Delivery Route Optimization using Genetic Algorithm (TSP)
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <cstdlib>
using namespace std;

double distM[11][11];
double tourDist(const vector<int>& t) {
    double d = distM[0][t[0]] + distM[t.back()][0];
    for (size_t i = 0; i + 1 < t.size(); i++) d += distM[t[i]][t[i+1]];
    return d;
}

vector<int> ox(const vector<int>& p1, const vector<int>& p2) {
    int n = p1.size(), a = rand()%n, b = rand()%n; if (a > b) swap(a, b);
    vector<int> c(n, -1); vector<bool> used(11, false);
    for (int i = a; i <= b; i++) { c[i] = p1[i]; used[p1[i]] = true; }
    int idx = (b + 1) % n;
    for (int i = 0; i < n; i++) {
        int g = p2[(b + 1 + i) % n];
        if (!used[g]) { c[idx] = g; used[g] = true; idx = (idx + 1) % n; }
    }
    return c;
}

int main() {
    srand(42);
    int gens; cout << "Enter generations (or 1 for 100): "; cin >> gens; if (gens <= 1) gens = 100;
    double x[11]={50,10,20,35,40,65,80,90,75,55,25}, y[11]={50,20,80,15,75,85,70,40,15,25,45};
    for (int i=0;i<11;i++) for (int j=0;j<11;j++) distM[i][j] = hypot(x[i]-x[j], y[i]-y[j]);

    const int POP = 50;
    vector<vector<int>> pop(POP, {1,2,3,4,5,6,7,8,9,10});
    for (auto& p : pop) random_shuffle(p.begin(), p.end());
    vector<int> best = pop[0]; double bestD = tourDist(best);
    cout << "Initial Distance: " << bestD << "\n";

    for (int g = 1; g <= gens; g++) {
        vector<double> d(POP);
        for (int i=0;i<POP;i++) { d[i]=tourDist(pop[i]); if (d[i]<bestD) { bestD=d[i]; best=pop[i]; } }
        if (g % 25 == 0 || g == gens) cout << "Gen " << g << " | Best Dist: " << bestD << " | Fit: " << 1.0/bestD << "\n";
        vector<vector<int>> np = {best};
        while ((int)np.size() < POP) {
            int p1 = rand()%POP, p2 = rand()%POP;
            int c1 = rand()%POP, c2 = rand()%POP;
            if (d[c1] < d[p1]) p1 = c1; if (d[c2] < d[p2]) p2 = c2;
            auto ch = ox(pop[p1], pop[p2]);
            if (rand()%5 == 0) swap(ch[rand()%10], ch[rand()%10]);
            np.push_back(ch);
        }
        pop = np;
    }
    cout << "Best Route: W -> "; for (int c : best) cout << "C" << c << " -> "; cout << "W\nMin Distance: " << bestD << "\n";
    return 0;
}
