// Q07: Tourist Route Recommendation using A* Search
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    string p[7] = {"Hotel", "OldTown", "Museum", "Garden", "Bridge", "Gallery", "Fort"};
    double h[7] = {12, 9, 8, 5, 4, 3, 0}, w[7][7] = {0};
    auto road = [&](int u, int v, double d) { w[u][v] = w[v][u] = d; };
    road(0,1,3); road(0,2,4.5); road(1,3,4); road(1,4,6); road(2,4,4);
    road(2,5,5.5); road(3,6,5.5); road(4,6,4.2); road(5,6,3.5);

    int s, g;
    cout << "Places 0..6 (0=Hotel, 6=Fort). Enter start and goal: ";
    if (!(cin >> s >> g) || s < 0 || s > 6 || g < 0 || g > 6) { cout << "Invalid.\n"; return 1; }

    vector<double> gS(7, 1e9), fS(7, 1e9); vector<int> par(7, -1), open = {s}, closed;
    vector<bool> vis(7, false); gS[s] = 0; fS[s] = h[s];
    int it = 0;
    while (!open.empty()) {
        int b = 0; for (int i = 1; i < (int)open.size(); i++) if (fS[open[i]] < fS[open[b]]) b = i;
        int u = open[b]; open.erase(open.begin() + b); vis[u] = true; closed.push_back(u);
        if (u != g) for (int v = 0; v < 7; v++)
            if (w[u][v] > 0 && !vis[v] && gS[u] + w[u][v] < gS[v]) {
                gS[v] = gS[u] + w[u][v]; fS[v] = gS[v] + h[v]; par[v] = u;
                if (find(open.begin(), open.end(), v) == open.end()) open.push_back(v);
            }
        cout << "Iter " << ++it << " | Open: "; for (int o : open) cout << p[o] << "(f=" << fS[o] << ") ";
        cout << "| Closed: "; for (int c : closed) cout << p[c] << " "; cout << "\n";
        if (u == g) break;
    }
    vector<int> path; for (int v = g; v != -1; v = par[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    cout << "Recommended Route: "; for (size_t i = 0; i < path.size(); i++) cout << p[path[i]] << (i+1<path.size()?" -> ":"");
    cout << "\nTotal Distance: " << gS[g] << " km\n";
    return 0;
}
