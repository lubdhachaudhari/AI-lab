// Q50: Tourist Route Recommendation using ACO (Hotel + 8 Attractions)
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double rnd() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    string nm[9]={"Hotel","Museum","Fort","Park","Lake","Gallery","Science","Market","Temple"};
    double x[9]={10,25,40,55,65,50,30,15,20}, y[9]={10,15,20,12,35,55,60,45,28};
    double d[9][9], tau[9][9];
    for (int i=0;i<9;i++) for (int j=0;j<9;j++) { d[i][j]=hypot(x[i]-x[j],y[i]-y[j]); tau[i][j]=1.0; }

    int iters; cout << "Enter ACO iterations (or 1 for 40): "; cin >> iters; if (iters <= 1) iters = 40;
    vector<int> best; double bestD = 1e9;
    for (int it=1; it<=iters; it++) {
        vector<vector<int>> tours(15); vector<double> td(15, 0);
        for (int k=0; k<15; k++) {
            vector<bool> vis(9, false); int u=0; vis[0]=true; tours[k]={0};
            for (int st=1; st<9; st++) {
                double p[9]={0}, sum=0;
                for (int v=0;v<9;v++) if (!vis[v]) { p[v]=tau[u][v]*pow(1.0/max(d[u][v],1e-6),2.5); sum+=p[v]; }
                double r=rnd()*sum, cum=0; int nxt=0;
                for (int v=0;v<9;v++) if (!vis[v]) { cum+=p[v]; nxt=v; if (cum>=r) break; }
                td[k]+=d[u][nxt]; u=nxt; vis[u]=true; tours[k].push_back(u);
            }
            td[k]+=d[u][0]; tours[k].push_back(0);
            if (td[k]<bestD) { bestD=td[k]; best=tours[k]; }
        }
        for (int i=0;i<9;i++) for (int j=0;j<9;j++) tau[i][j]=max(0.02, 0.55*tau[i][j]);
        for (int k=0;k<15;k++) for (size_t s=0;s+1<tours[k].size();s++) {
            int u=tours[k][s], v=tours[k][s+1]; tau[u][v]+=80.0/td[k]; tau[v][u]+=80.0/td[k];
        }
        if (it % 10 == 0 || it == iters) cout << "Iter " << it << " | Best Distance: " << bestD << " km\n";
    }
    cout << "Itinerary: "; for (size_t i=0;i<best.size();i++) cout << nm[best[i]] << (i+1<best.size()?" -> ":"");
    cout << "\nTotal Distance: " << bestD << " km\n";
    return 0;
}
