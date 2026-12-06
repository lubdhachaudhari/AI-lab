// Q53: Electric Vehicle Route Planning with Charging Stations using ACO
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double rnd() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    string nm[8]={"Start","N1","CS_North","N3","CS_Cent","N5","CS_East","Dest"};
    bool chg[8]={0,0,1,0,1,0,1,0};
    double w[8][8]={0}, tau[8][8]={0};
    auto road=[&](int u,int v,double d){ w[u][v]=w[v][u]=d; tau[u][v]=tau[v][u]=1.0; };
    road(0,1,14); road(0,2,18); road(1,3,15); road(1,4,12); road(2,4,14); road(2,5,20);
    road(3,7,18); road(4,5,11); road(4,6,13); road(5,7,16); road(6,7,12);

    double maxBatt; cout << "Enter EV battery kWh (25-40, or 1 for 30): ";
    if (!(cin >> maxBatt) || maxBatt <= 0) { cout << "Invalid.\n"; return 1; }
    if (maxBatt == 1) maxBatt = 30;

    vector<int> best; double bestD = 1e9;
    for (int it=1; it<=40; it++) {
        vector<vector<int>> ps; vector<double> ds;
        for (int k=0; k<20; k++) {
            vector<bool> vis(8, false); vector<int> path={0}; vis[0]=true; int u=0; double b=maxBatt, td=0;
            while (u != 7) {
                double p[8]={0}, sum=0;
                for (int v=0;v<8;v++) if (w[u][v]>0 && !vis[v] && w[u][v]<=b) {
                    p[v]=tau[u][v]*pow((chg[v]?1.5:1.0)/w[u][v], 2.0); sum+=p[v];
                }
                if (sum <= 0) break;
                double r=rnd()*sum, cum=0; int nxt=0;
                for (int v=0;v<8;v++) if (p[v]>0) { cum+=p[v]; nxt=v; if (cum>=r) break; }
                td+=w[u][nxt]; b-=w[u][nxt]; u=nxt; vis[u]=true; path.push_back(u);
                if (chg[u]) b = maxBatt;
            }
            if (u == 7) { ps.push_back(path); ds.push_back(td); if (td<bestD) { bestD=td; best=path; } }
        }
        for (int i=0;i<8;i++) for (int j=0;j<8;j++) if (w[i][j]>0) tau[i][j]=max(0.05, 0.6*tau[i][j]);
        for (size_t i=0;i<ps.size();i++) for (size_t s=0;s+1<ps[i].size();s++) {
            int u=ps[i][s], v=ps[i][s+1]; tau[u][v]+=50.0/ds[i]; tau[v][u]+=50.0/ds[i];
        }
        if (it % 10 == 0) cout << "Iter " << it << " | Best Dist: " << (best.empty() ? -1 : bestD) << " km\n";
    }
    if (best.empty()) cout << "No feasible EV route.\n";
    else {
        for (size_t i=0;i<best.size();i++) cout << nm[best[i]] << (i+1<best.size()?" -> ":"");
        cout << "\nTotal Distance: " << bestD << " km\n";
    }
    return 0;
}
