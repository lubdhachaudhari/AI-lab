// Q49: Computer Network Routing using ACO (10 Routers)
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double rnd() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    double w[10][10]={0}, tau[10][10]={0};
    auto link=[&](int u,int v,int c,int d){ w[u][v]=w[v][u]=c+0.5*d; tau[u][v]=tau[v][u]=1.0; };
    link(0,1,4,5); link(0,2,3,8); link(0,3,7,4); link(1,4,5,6); link(1,5,8,5); link(2,4,6,4);
    link(2,6,4,7); link(3,6,3,5); link(3,7,6,6); link(4,8,5,4); link(5,8,2,6); link(5,9,7,5);
    link(6,7,2,3); link(6,8,6,4); link(7,9,5,4); link(8,9,3,3);

    int dummy; cout << "Press 1 to run Network Routing ACO (R0 -> R9): "; cin >> dummy;
    vector<int> best; double bestW = 1e9;
    for (int it=1; it<=40; it++) {
        vector<vector<int>> ps; vector<double> ws;
        for (int k=0; k<15; k++) {
            vector<bool> vis(10,false); vector<int> path={0}; vis[0]=true; int u=0; double tot=0;
            while (u != 9) {
                double p[10]={0}, sum=0;
                for (int v=0;v<10;v++) if (w[u][v]>0 && !vis[v]) { p[v]=tau[u][v]*pow(1.0/w[u][v],2.0); sum+=p[v]; }
                if (sum <= 0) break;
                double r=rnd()*sum, cum=0; int nxt=0;
                for (int v=0;v<10;v++) if (p[v]>0) { cum+=p[v]; nxt=v; if (cum>=r) break; }
                tot+=w[u][nxt]; u=nxt; vis[u]=true; path.push_back(u);
            }
            if (u == 9) { ps.push_back(path); ws.push_back(tot); if (tot<bestW) { bestW=tot; best=path; } }
        }
        for (int i=0;i<10;i++) for (int j=0;j<10;j++) if (w[i][j]>0) tau[i][j]=max(0.05, 0.6*tau[i][j]);
        for (size_t i=0;i<ps.size();i++) for (size_t s=0;s+1<ps[i].size();s++) {
            int u=ps[i][s], v=ps[i][s+1]; tau[u][v]+=30.0/ws[i]; tau[v][u]+=30.0/ws[i];
        }
        if (it % 10 == 0) cout << "Iter " << it << " | Best Weighted Cost: " << bestW << "\n";
    }
    cout << "Route: "; for (size_t i=0;i<best.size();i++) cout << "R" << best[i] << (i+1<best.size()?" -> ":"");
    cout << "\nMin Combined Cost: " << bestW << "\n";
    return 0;
}
