// Q57: Telecom Communication Tower Placement using ACO
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

struct Site { double x, y, r, cost; };
double rnd() { return (double)rand() / RAND_MAX; }

double evalTowers(const vector<int>& sel, Site st[8], double& covPct, double& totCost) {
    totCost = 0; for (int s=0;s<8;s++) if (sel[s]) totCost += st[s].cost;
    int cov = 0;
    for (int gx=0; gx<20; gx++) for (int gy=0; gy<20; gy++)
        for (int s=0; s<8; s++)
            if (sel[s] && hypot(gx+0.5-st[s].x, gy+0.5-st[s].y) <= st[s].r) { cov++; break; }
    covPct = cov * 100.0 / 400.0;
    return covPct - 0.12 * totCost;
}

int main() {
    srand(42);
    Site st[8] = {{4,4,7,50},{15,5,7,55},{5,15,7,52},{15,15,7,58},{10,10,8,75},{10,3,6,40},{3,10,6,42},{17,10,6,45}};
    int iters; cout << "Enter ACO iterations (or 1 for 30): "; cin >> iters; if (iters <= 1) iters = 30;
    vector<double> tau(8, 1.0); vector<int> best(8, 0); double bestF=-1e9, bestCov=0, bestCost=0;

    for (int it=1; it<=iters; it++) {
        vector<vector<int>> sels(15, vector<int>(8, 0)); vector<double> fs(15);
        for (int k=0; k<15; k++) {
            int nPick = 2 + rand()%4; vector<bool> used(8, false);
            for (int step=0; step<nPick; step++) {
                double p[8]={0}, sum=0;
                for (int s=0;s<8;s++) if (!used[s]) { p[s]=tau[s]*(st[s].r*st[s].r)/st[s].cost; sum+=p[s]; }
                double r=rnd()*sum, cum=0; int pk=0;
                for (int s=0;s<8;s++) if (!used[s]) { cum+=p[s]; pk=s; if (cum>=r) break; }
                used[pk]=true; sels[k][pk]=1;
            }
            double cov=0, cst=0; fs[k]=evalTowers(sels[k], st, cov, cst);
            if (fs[k]>bestF) { bestF=fs[k]; best=sels[k]; bestCov=cov; bestCost=cst; }
        }
        for (int s=0;s<8;s++) tau[s]=max(0.05, 0.65*tau[s]);
        for (int k=0;k<15;k++) for (int s=0;s<8;s++) if (sels[k][s]) tau[s]+=max(0.1, fs[k]/20.0);
        if (it % 10 == 0 || it == iters) cout << "Iter " << it << " | Cov: " << bestCov << "% | Cost: $" << bestCost << "k\n";
    }
    cout << "Selected Sites: "; for (int s=0;s<8;s++) if (best[s]) cout << "S" << s+1 << " ";
    cout << "\nCoverage: " << bestCov << "% | Total Cost: $" << bestCost << "k\n";
    return 0;
}
