// Q06: Smart City & Warehouse Grid Navigation using A* Search
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

int main() {
    int mode;
    cout << "A* Mode (1=Smart City Graph, 2=Warehouse 5x5 Grid): ";
    if (!(cin >> mode) || (mode != 1 && mode != 2)) { cout << "Invalid.\n"; return 1; }

    if (mode == 1) {
        string name[6] = {"CityCenter", "TechPark", "Mall", "Univ", "Station", "Airport"};
        double h[6] = {14, 10, 11, 6, 4, 0}, w[6][6] = {0};
        auto road = [&](int u, int v, double d) { w[u][v] = w[v][u] = d; };
        road(0,1,4); road(0,2,3); road(1,3,5); road(2,3,6); road(2,4,8); road(3,5,6); road(4,5,4.5);

        vector<double> g(6, 1e9), f(6, 1e9); vector<int> par(6, -1), open = {0}, closed;
        vector<bool> vis(6, false); g[0] = 0; f[0] = h[0];
        int it = 0;
        while (!open.empty()) {
            int b = 0; for (int i = 1; i < (int)open.size(); i++) if (f[open[i]] < f[open[b]]) b = i;
            int u = open[b]; open.erase(open.begin() + b); vis[u] = true; closed.push_back(u);
            if (u != 5) for (int v = 0; v < 6; v++)
                if (w[u][v] > 0 && !vis[v] && g[u] + w[u][v] < g[v]) {
                    g[v] = g[u] + w[u][v]; f[v] = g[v] + h[v]; par[v] = u;
                    if (find(open.begin(), open.end(), v) == open.end()) open.push_back(v);
                }
            cout << "Iter " << ++it << " | Open: "; for (int o : open) cout << name[o] << "(f=" << f[o] << ") ";
            cout << "| Closed: "; for (int c : closed) cout << name[c] << " "; cout << "\n";
            if (u == 5) break;
        }
        vector<int> path; for (int v = 5; v != -1; v = par[v]) path.push_back(v);
        reverse(path.begin(), path.end());
        cout << "Optimal Route: "; for (size_t i = 0; i < path.size(); i++) cout << name[path[i]] << (i+1<path.size()?" -> ":"");
        cout << "\nTotal Distance: " << g[5] << " km\n";
    } else {
        int grid[5][5] = {{0,0,0,1,0},{1,1,0,1,0},{0,0,0,0,0},{0,1,1,1,0},{0,0,0,0,0}};
        int g[25], f[25], par[25], dr[4]={-1,1,0,0}, dc[4]={0,0,-1,1};
        bool vis[25] = {false}; fill(g, g+25, 1e9); fill(f, f+25, 1e9); fill(par, par+25, -1);
        vector<int> open = {0}, closed; g[0] = 0; f[0] = 8;
        int it = 0;
        while (!open.empty()) {
            int b = 0; for (int i = 1; i < (int)open.size(); i++) if (f[open[i]] < f[open[b]]) b = i;
            int u = open[b]; open.erase(open.begin() + b); vis[u] = true; closed.push_back(u);
            if (u != 24) for (int d = 0; d < 4; d++) {
                int nr = u/5 + dr[d], nc = u%5 + dc[d], v = nr*5 + nc;
                if (nr>=0 && nr<5 && nc>=0 && nc<5 && !grid[nr][nc] && !vis[v] && g[u]+1 < g[v]) {
                    g[v] = g[u] + 1; f[v] = g[v] + abs(4-nr) + abs(4-nc); par[v] = u;
                    if (find(open.begin(), open.end(), v) == open.end()) open.push_back(v);
                }
            }
            cout << "Iter " << ++it << " | Open: " << open.size() << " | Closed: " << closed.size() << "\n";
            if (u == 24) break;
        }
        char disp[5][5];
        for (int r=0; r<5; r++) for (int c=0; c<5; c++) disp[r][c] = grid[r][c] ? '#' : '.';
        for (int v = 24; v != -1; v = par[v]) disp[v/5][v%5] = '*';
        disp[0][0] = 'S'; disp[4][4] = 'G';
        for (int r=0; r<5; r++) { for (int c=0; c<5; c++) cout << disp[r][c] << " "; cout << "\n"; }
        cout << "Optimal Cost: " << g[24] << " steps\n";
    }
    return 0;
}
