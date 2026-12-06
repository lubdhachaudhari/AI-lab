// Q01: Emergency Ambulance Dispatch using A* Search
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

int main() {
    int n = 7;
    string name[7] = {"S", "A", "B", "C", "D", "E", "G"};
    double x[7] = {0, 2, 1, 4, 3, 6, 7}, y[7] = {0, 1, 3, 2, 5, 3, 5};
    double w[7][7] = {0};
    auto edge = [&](int u, int v, double t) { w[u][v] = w[v][u] = t; };
    edge(0,1,3); edge(0,2,4); edge(1,3,2.5); edge(1,2,2.8);
    edge(2,4,3.5); edge(3,4,3.2); edge(3,5,2.5); edge(4,6,4.5); edge(5,6,2.8);

    int s, g;
    cout << "Nodes (0=S..6=G). Enter start and goal (e.g. 0 6): ";
    if (!(cin >> s >> g) || s < 0 || s >= n || g < 0 || g >= n) {
        cout << "Invalid input.\n"; return 1;
    }

    auto h = [&](int u) { return hypot(x[u] - x[g], y[u] - y[g]); };
    vector<double> gScore(n, 1e9), fScore(n, 1e9);
    vector<int> parent(n, -1), openList = {s}, closedList;
    vector<bool> closed(n, false);
    gScore[s] = 0; fScore[s] = h(s);

    int iter = 0;
    while (!openList.empty()) {
        int best = 0;
        for (int i = 1; i < (int)openList.size(); i++)
            if (fScore[openList[i]] < fScore[openList[best]]) best = i;
        int u = openList[best];
        openList.erase(openList.begin() + best);
        closed[u] = true; closedList.push_back(u);

        if (u != g) {
            for (int v = 0; v < n; v++) {
                if (w[u][v] > 0 && !closed[v] && gScore[u] + w[u][v] < gScore[v]) {
                    gScore[v] = gScore[u] + w[u][v];
                    fScore[v] = gScore[v] + h(v);
                    parent[v] = u;
                    if (find(openList.begin(), openList.end(), v) == openList.end()) openList.push_back(v);
                }
            }
        }
        cout << "Iter " << ++iter << " | Open: ";
        for (int o : openList) cout << name[o] << "(f=" << fScore[o] << ") ";
        cout << "| Closed: ";
        for (int c : closedList) cout << name[c] << " ";
        cout << "\n";
        if (u == g) break;
    }

    if (gScore[g] >= 1e9) { cout << "No path found.\n"; return 0; }
    vector<int> path;
    for (int v = g; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    cout << "Optimal Path: ";
    for (size_t i = 0; i < path.size(); i++) cout << name[path[i]] << (i + 1 < path.size() ? " -> " : "");
    cout << "\nTotal Travel Time: " << gScore[g] << " min\n";
    return 0;
}
