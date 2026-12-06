// Q05: Municipal Water Supply Network Connectivity (DFS and BFS)
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

string junc[8] = {"Reservoir", "Pump", "North", "East", "Tank", "ResArea", "IsoA", "IsoB"};
vector<int> adj[8];

void dfs(int u, int t, vector<bool>& vis, vector<int>& seq, vector<int>& path, bool& found) {
    vis[u] = true; seq.push_back(u);
    if (!found) { path.push_back(u); if (u == t) found = true; }
    for (int v : adj[u]) if (!vis[v]) dfs(v, t, vis, seq, path, found);
    if (!found) path.pop_back();
}

int main() {
    auto add = [&](int u, int v) { adj[u].push_back(v); adj[v].push_back(u); };
    add(0,1); add(1,2); add(1,3); add(2,4); add(3,4); add(4,5); add(6,7); // 6,7 unreachable

    int s, t;
    cout << "Junctions 0..7 (0=Reservoir, 5=ResArea). Enter reservoir and target: ";
    if (!(cin >> s >> t) || s < 0 || s > 7 || t < 0 || t > 7) { cout << "Invalid.\n"; return 1; }

    vector<bool> visB(8, false); vector<int> par(8, -1), bfsVis, bfsPath;
    queue<int> q; q.push(s); visB[s] = true;
    while (!q.empty()) {
        int u = q.front(); q.pop(); bfsVis.push_back(u);
        for (int v : adj[u]) if (!visB[v]) { visB[v] = true; par[v] = u; q.push(v); }
    }
    if (visB[t]) { for (int v = t; v != -1; v = par[v]) bfsPath.push_back(v); reverse(bfsPath.begin(), bfsPath.end()); }

    vector<bool> visD(8, false); vector<int> dfsVis, dfsPath; bool found = false;
    dfs(s, t, visD, dfsVis, dfsPath, found);

    cout << "Path Exists: " << (visB[t] ? "YES" : "NO") << "\n";
    auto show = [&](string lbl, const vector<int>& v) {
        cout << lbl << ": ";
        for (size_t i = 0; i < v.size(); i++) cout << junc[v[i]] << (i + 1 < v.size() ? " -> " : "");
        cout << "\n";
    };
    show("BFS Visited", bfsVis); show("BFS Path   ", bfsPath);
    show("DFS Visited", dfsVis); show("DFS Path   ", dfsPath);
    cout << "Unreachable Junctions: ";
    for (int i = 0; i < 8; i++) if (!visB[i]) cout << junc[i] << " ";
    cout << "\n";
    return 0;
}
