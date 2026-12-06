// Q45: Computer Network Routing using PSO (10 Routers)
#include <iostream>
#include <vector>
#include <cstdlib>
using namespace std;

int lc[10][10]={0}, ld[10][10]={0};
double rnd() { return (double)rand() / RAND_MAX; }

double decode(const vector<double>& prio, vector<int>& path, int& cSum, int& dSum) {
    path = {0}; vector<bool> vis(10, false); vis[0] = true; int u = 0; cSum = dSum = 0;
    while (u != 9) {
        int nxt = -1; double bp = -1e9;
        for (int v=0; v<10; v++) if (lc[u][v] && !vis[v]) {
            double sc = prio[v] + (v == 9 ? 0.5 : 0.0);
            if (sc > bp) { bp = sc; nxt = v; }
        }
        if (nxt == -1) return 1e6;
        cSum += lc[u][nxt]; dSum += ld[u][nxt]; u = nxt; vis[u] = true; path.push_back(u);
    }
    return cSum + 0.5 * dSum;
}

int main() {
    srand(42);
    auto link = [&](int u, int v, int c, int d) { lc[u][v]=lc[v][u]=c; ld[u][v]=ld[v][u]=d; };
    link(0,1,4,5); link(0,2,3,8); link(0,3,7,4); link(1,4,5,6); link(1,5,8,5); link(2,4,6,4);
    link(2,6,4,7); link(3,6,3,5); link(3,7,6,6); link(4,8,5,4); link(5,8,2,6); link(5,9,7,5);
    link(6,7,2,3); link(6,8,6,4); link(7,9,5,4); link(8,9,3,3);

    int dummy; cout << "Press 1 to run Network Routing PSO (R0 -> R9): "; cin >> dummy;
    const int SW = 30;
    vector<vector<double>> x(SW, vector<double>(10)), v(SW, vector<double>(10)), pb(SW, vector<double>(10));
    vector<double> pbF(SW), gb(10); double gbF=1e9; vector<int> bestP; int bC=0, bD=0;

    for (int i=0;i<SW;i++) {
        for (int r=0;r<10;r++) { x[i][r]=rnd()*10; v[i][r]=rnd()*2-1; pb[i][r]=x[i][r]; }
        vector<int> p; int c=0,d=0; pbF[i]=decode(x[i], p, c, d);
        if (pbF[i]<gbF) { gbF=pbF[i]; gb=x[i]; bestP=p; bC=c; bD=d; }
    }
    for (int it=1; it<=40; it++) {
        for (int i=0;i<SW;i++) {
            for (int r=0;r<10;r++) {
                v[i][r] = 0.7*v[i][r] + 1.5*rnd()*(pb[i][r]-x[i][r]) + 1.5*rnd()*(gb[r]-x[i][r]);
                x[i][r] = max(0.0, min(10.0, x[i][r] + v[i][r]));
            }
            vector<int> p; int c=0,d=0; double f=decode(x[i], p, c, d);
            if (f<pbF[i]) { pbF[i]=f; pb[i]=x[i]; if (f<gbF) { gbF=f; gb=x[i]; bestP=p; bC=c; bD=d; } }
        }
        if (it % 10 == 0) cout << "Iter " << it << " | Weighted Cost: " << gbF << "\n";
    }
    cout << "Route: "; for (size_t i=0;i<bestP.size();i++) cout << "R" << bestP[i] << (i+1<bestP.size()?" -> ":"");
    cout << "\nCost=" << bC << ", Delay=" << bD << "ms, Objective=" << gbF << "\n";
    return 0;
}
