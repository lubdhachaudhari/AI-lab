// Q48: Ambulance Shortest-Time Route using ACO
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double rnd() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    string nm[8]={"Hospital","SigA","CirB","BrgC","MktD","PrkE","FlyF","Emergency"};
    double w[8][8]={0}, tau[8][8]={0};
    auto road=[&](int u,int v,double t){ w[u][v]=w[v][u]=t; tau[u][v]=tau[v][u]=1.0; };
    road(0,1,4); road(0,2,6); road(1,3,5); road(1,4,7); road(2,4,3.5); road(2,5,6.5);
    road(3,6,4.5); road(4,6,5.5); road(4,7,8); road(5,7,4); road(6,7,3);

    int iters; cout << "Enter ACO iterations (or 1 for 40): "; cin >> iters; if (iters <= 1) iters = 40;
    vector<int> best; double bestT = 1e9;

    for (int it=1; it<=iters; it++) {
        vector<vector<int>> paths; vector<double> ts;
        for (int k=0; k<15; k++) {
            vector<bool> vis(8, false); vector<int> path={0}; vis[0]=true; int u=0; double tot=0;
            while (u != 7) {
                double p[8]={0}, sum=0;
                for (int v=0;v<8;v++) if (w[u][v]>0 && !vis[v]) { p[v]=tau[u][v]*pow(1.0/w[u][v], 2.0); sum+=p[v]; }
                if (sum <= 0) break;
                double r=rnd()*sum, cum=0; int nxt=0;
                for (int v=0;v<8;v++) if (p[v]>0) { cum+=p[v]; nxt=v; if (cum>=r) break; }
                tot+=w[u][nxt]; u=nxt; vis[u]=true; path.push_back(u);
            }
            if (u == 7) { paths.push_back(path); ts.push_back(tot); if (tot<bestT) { bestT=tot; best=path; } }
        }
        for (int i=0;i<8;i++) for (int j=0;j<8;j++) if (w[i][j]>0) tau[i][j]=max(0.05, 0.6*tau[i][j]);
        for (size_t i=0;i<paths.size();i++) for (size_t s=0;s+1<paths[i].size();s++) {
            int u=paths[i][s], v=paths[i][s+1]; tau[u][v]+=20.0/ts[i]; tau[v][u]+=20.0/ts[i];
        }
        if (it % 10 == 0 || it == iters) cout << "Iter " << it << " | Best Time: " << bestT << " min\n";
    }
    cout << "Route: "; for (size_t i=0;i<best.size();i++) cout << nm[best[i]] << (i+1<best.size()?" -> ":"");
    cout << "\nMin Travel Time: " << bestT << " min\n";
    return 0;
}
