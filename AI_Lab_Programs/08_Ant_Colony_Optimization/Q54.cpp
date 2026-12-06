// Q54: Water Pipeline Network Design using ACO (Spanning Tree)
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double rnd() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    double cost[7][7]={0}, tau[7][7]={0};
    auto pipe=[&](int u,int v,double c){ cost[u][v]=cost[v][u]=c; tau[u][v]=tau[v][u]=1.0; };
    pipe(0,1,12); pipe(0,2,18); pipe(0,3,25); pipe(1,2,10); pipe(1,4,22); pipe(2,3,14);
    pipe(2,4,16); pipe(2,5,20); pipe(3,5,11); pipe(3,6,24); pipe(4,5,15); pipe(4,6,17); pipe(5,6,13);

    int iters; cout << "Enter ACO iterations (or 1 for 40): "; cin >> iters; if (iters <= 1) iters = 40;
    vector<pair<int,int>> best; double bestC = 1e9;

    for (int it=1; it<=iters; it++) {
        vector<vector<pair<int,int>>> trees(15); vector<double> tc(15, 0);
        for (int k=0; k<15; k++) {
            vector<bool> in(7, false); in[0]=true;
            for (int cnt=1; cnt<7; cnt++) {
                vector<pair<int,int>> eds; vector<double> pr; double sum=0;
                for (int u=0;u<7;u++) if (in[u]) for (int v=0;v<7;v++) if (!in[v] && cost[u][v]>0) {
                    double p = tau[u][v]*pow(1.0/cost[u][v], 2.5);
                    eds.push_back({u,v}); pr.push_back(p); sum+=p;
                }
                double r=rnd()*sum, cum=0; int pk=0;
                for (size_t e=0;e<eds.size();e++) { cum+=pr[e]; pk=e; if (cum>=r) break; }
                in[eds[pk].second]=true; trees[k].push_back(eds[pk]); tc[k]+=cost[eds[pk].first][eds[pk].second];
            }
            if (tc[k]<bestC) { bestC=tc[k]; best=trees[k]; }
        }
        for (int i=0;i<7;i++) for (int j=0;j<7;j++) if (cost[i][j]>0) tau[i][j]=max(0.05, 0.6*tau[i][j]);
        for (int k=0;k<15;k++) for (auto& e : trees[k]) { tau[e.first][e.second]+=100.0/tc[k]; tau[e.second][e.first]+=100.0/tc[k]; }
        if (it % 10 == 0 || it == iters) cout << "Iter " << it << " | Best Cost: $" << bestC << "k\n";
    }
    for (auto& e : best) cout << "Node " << e.first << " -- Node " << e.second << " ($" << cost[e.first][e.second] << "k)\n";
    cout << "Total Installation Cost: $" << bestC << "k\n";
    return 0;
}
