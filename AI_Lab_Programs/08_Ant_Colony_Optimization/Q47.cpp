// Q47: Logistics Delivery Route Optimization using ACO (TSP)
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double rnd() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    double x[11]={50,10,20,35,40,65,80,90,75,55,25}, y[11]={50,20,80,15,75,85,70,40,15,25,45};
    double d[11][11], tau[11][11];
    for (int i=0;i<11;i++) for (int j=0;j<11;j++) { d[i][j]=hypot(x[i]-x[j],y[i]-y[j]); tau[i][j]=1.0; }

    int iters; cout << "Enter ACO iterations (or 1 for 50): "; cin >> iters; if (iters <= 1) iters = 50;
    vector<int> best; double bestD = 1e9;

    for (int it=1; it<=iters; it++) {
        vector<vector<int>> tours(15); vector<double> td(15, 0);
        for (int k=0; k<15; k++) {
            vector<bool> vis(11, false); int u = 0; vis[0] = true; tours[k] = {0};
            for (int st=1; st<11; st++) {
                double p[11]={0}, sum=0;
                for (int v=0; v<11; v++) if (!vis[v]) { p[v]=tau[u][v]*pow(1.0/max(d[u][v],1e-6), 3.0); sum+=p[v]; }
                double r=rnd()*sum, cum=0; int nxt=0;
                for (int v=0; v<11; v++) if (!vis[v]) { cum+=p[v]; nxt=v; if (cum>=r) break; }
                td[k]+=d[u][nxt]; u=nxt; vis[u]=true; tours[k].push_back(u);
            }
            td[k]+=d[u][0]; tours[k].push_back(0);
            if (td[k]<bestD) { bestD=td[k]; best=tours[k]; }
        }
        for (int i=0;i<11;i++) for (int j=0;j<11;j++) tau[i][j]=max(0.01, 0.5*tau[i][j]);
        for (int k=0;k<15;k++) for (size_t s=0;s+1<tours[k].size();s++) {
            int u=tours[k][s], v=tours[k][s+1]; tau[u][v]+=100.0/td[k]; tau[v][u]+=100.0/td[k];
        }
        if (it % 10 == 0 || it == iters) cout << "Iter " << it << " | Best Dist: " << bestD << " | Pheromone[0][" << best[1] << "]=" << tau[0][best[1]] << "\n";
    }
    cout << "Best Route: "; for (size_t i=0;i<best.size();i++) cout << (best[i]?"C"+to_string(best[i]):"W") << (i+1<best.size()?" -> ":"");
    cout << "\nMin Distance: " << bestD << "\n";
    return 0;
}
