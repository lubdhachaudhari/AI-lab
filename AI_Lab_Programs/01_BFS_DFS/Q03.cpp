// Q03: Campus Fire Evacuation Route Finder using BFS and DFS
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

string names[8] = {"Science", "Library", "Lab", "Admin", "Cafe", "Hostel", "Hall", "SafePoint"};
vector<int> adj[8];

bool dfs(int u, int g, vector<bool>& vis, vector<int>& visitedSeq, vector<int>& path) {
    vis[u] = true; visitedSeq.push_back(u); path.push_back(u);
    if (u == g) return true;
    for (int v : adj[u])
        if (!vis[v] && dfs(v, g, vis, visitedSeq, path)) return true;
    path.pop_back();
    return false;
}

int main() {
    auto add = [&](int u, int v) { adj[u].push_back(v); adj[v].push_back(u); };
    add(0,1); add(0,2); add(1,3); add(2,4); add(2,5); add(3,7); add(4,6); add(5,6); add(6,7);

    int s, g;
    cout << "Buildings 0..7 (0=Science, 7=SafePoint). Enter start and goal: ";
    if (!(cin >> s >> g) || s < 0 || s > 7 || g < 0 || g > 7) { cout << "Invalid.\n"; return 1; }

    // BFS
    vector<bool> visB(8, false); vector<int> par(8, -1), bfsVis, bfsPath;
    queue<int> q; q.push(s); visB[s] = true;
    while (!q.empty()) {
        int u = q.front(); q.pop(); bfsVis.push_back(u);
        if (u == g) break;
        for (int v : adj[u]) if (!visB[v]) { visB[v] = true; par[v] = u; q.push(v); }
    }
    if (visB[g]) { for (int v = g; v != -1; v = par[v]) bfsPath.push_back(v); reverse(bfsPath.begin(), bfsPath.end()); }

    // DFS
    vector<bool> visD(8, false); vector<int> dfsVis, dfsPath;
    dfs(s, g, visD, dfsVis, dfsPath);

    auto show = [&](string lbl, const vector<int>& seq) {
        cout << lbl << ": ";
        for (size_t i = 0; i < seq.size(); i++) cout << names[seq[i]] << (i + 1 < seq.size() ? " -> " : "");
        cout << "\n";
    };
    show("BFS Visited", bfsVis); show("BFS Path   ", bfsPath);
    show("DFS Visited", dfsVis); show("DFS Path   ", dfsPath);
    cout << "BFS Edges = " << (int)bfsPath.size() - 1 << ", DFS Edges = " << (int)dfsPath.size() - 1 << "\n";
    cout << "BFS always finds the shortest path in terms of edges.\n";
    return 0;
}
