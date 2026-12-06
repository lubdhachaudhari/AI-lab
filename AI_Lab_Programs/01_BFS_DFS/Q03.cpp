/*
 * Problem 3: University Campus Evacuation Route Finder using BFS and DFS
 * Description:
 *   Models a university campus as an undirected graph of buildings connected
 *   by corridors. Uses BFS and DFS to find an evacuation route from a source
 *   building to a designated safe assembly point, displays visited sequences,
 *   compares generated paths, and identifies which algorithm guarantees the
 *   shortest path in terms of number of edges.
 */

#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <string>
#include <algorithm>

using namespace std;

// Perform Breadth-First Search (BFS) from start to goal
vector<int> runBFS(int n, const vector<vector<int>>& adj, int start, int goal, vector<int>& visitedOrder) {
    vector<bool> visited(n, false);
    vector<int> parent(n, -1);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    bool found = false;
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        visitedOrder.push_back(curr);

        if (curr == goal) {
            found = true;
            break;
        }

        for (size_t i = 0; i < adj[curr].size(); i++) {
            int next = adj[curr][i];
            if (!visited[next]) {
                visited[next] = true;
                parent[next] = curr;
                q.push(next);
            }
        }
    }

    vector<int> path;
    if (found) {
        for (int v = goal; v != -1; v = parent[v]) {
            path.push_back(v);
        }
        reverse(path.begin(), path.end());
    }
    return path;
}

// Perform Depth-First Search (DFS) from start to goal (iterative using stack)
vector<int> runDFS(int n, const vector<vector<int>>& adj, int start, int goal, vector<int>& visitedOrder) {
    vector<bool> visited(n, false);
    vector<int> parent(n, -1);
    stack<int> st;

    st.push(start);
    bool found = false;

    while (!st.empty()) {
        int curr = st.top();
        st.pop();

        if (visited[curr]) continue;
        visited[curr] = true;
        visitedOrder.push_back(curr);

        if (curr == goal) {
            found = true;
            break;
        }

        // Push neighbors in reverse order so lower-index neighbors are explored first
        for (int i = (int)adj[curr].size() - 1; i >= 0; i--) {
            int next = adj[curr][i];
            if (!visited[next]) {
                if (parent[next] == -1 && next != start) {
                    parent[next] = curr;
                }
                st.push(next);
            }
        }
    }

    vector<int> path;
    if (found) {
        for (int v = goal; v != -1; v = parent[v]) {
            path.push_back(v);
        }
        reverse(path.begin(), path.end());
    }
    return path;
}

void printSequence(const vector<int>& seq, const vector<string>& names) {
    if (seq.empty()) {
        cout << "None";
        return;
    }
    for (size_t i = 0; i < seq.size(); i++) {
        cout << names[seq[i]];
        if (i + 1 < seq.size()) cout << " -> ";
    }
}

int main() {
    cout << "====================================================\n";
    cout << " Q03: Campus Fire Evacuation Route (BFS vs DFS)\n";
    cout << "====================================================\n";
    cout << "1. Use built-in sample university campus\n";
    cout << "2. Enter custom campus graph\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    int n = 0, start = 0, goal = 0;
    vector<string> names;
    vector<vector<int>> adj;

    if (choice == 1) {
        n = 8;
        names = {
            "Science_Block", "Library", "Lab_Building", "Admin_Block",
            "Cafeteria", "Hostel", "Sports_Hall", "Safe_Assembly_Point"
        };
        adj.assign(n, vector<int>());
        auto addCorridor = [&](int u, int v) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        };
        addCorridor(0, 1);
        addCorridor(0, 2);
        addCorridor(1, 3);
        addCorridor(2, 4);
        addCorridor(2, 5);
        addCorridor(3, 7);
        addCorridor(4, 6);
        addCorridor(5, 6);
        addCorridor(6, 7);

        start = 0; // Science_Block
        goal = 7;  // Safe_Assembly_Point
    } else {
        cout << "Enter number of buildings (>= 2): ";
        while (!(cin >> n) || n < 2) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Enter >= 2: ";
        }
        names.resize(n);
        adj.assign(n, vector<int>());

        for (int i = 0; i < n; i++) {
            cout << "Building " << i << " name: ";
            cin >> names[i];
        }

        int m;
        cout << "Enter number of corridors: ";
        while (!(cin >> m) || m < 0) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Enter >= 0: ";
        }

        for (int i = 0; i < m; i++) {
            int u, v;
            cout << "Corridor " << i + 1 << " (u v, 0-based): ";
            cin >> u >> v;
            if (u < 0 || u >= n || v < 0 || v >= n) {
                cout << "Invalid indices! Try again.\n";
                i--;
                continue;
            }
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        cout << "Enter source building index (0 to " << n - 1 << "): ";
        while (!(cin >> start) || start < 0 || start >= n) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid index: ";
        }
        cout << "Enter safe assembly point index (0 to " << n - 1 << "): ";
        while (!(cin >> goal) || goal < 0 || goal >= n) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid index: ";
        }
    }

    vector<int> bfsVisited, dfsVisited;
    vector<int> bfsPath = runBFS(n, adj, start, goal, bfsVisited);
    vector<int> dfsPath = runDFS(n, adj, start, goal, dfsVisited);

    cout << "\n--- BFS Evacuation Result ---\n";
    cout << "Visited sequence : ";
    printSequence(bfsVisited, names);
    cout << "\nEvacuation path  : ";
    printSequence(bfsPath, names);
    cout << "\nEdges in path    : " << (bfsPath.empty() ? -1 : (int)bfsPath.size() - 1) << "\n";

    cout << "\n--- DFS Evacuation Result ---\n";
    cout << "Visited sequence : ";
    printSequence(dfsVisited, names);
    cout << "\nEvacuation path  : ";
    printSequence(dfsPath, names);
    cout << "\nEdges in path    : " << (dfsPath.empty() ? -1 : (int)dfsPath.size() - 1) << "\n";

    cout << "\n--- Comparison ---\n";
    if (bfsPath.empty() && dfsPath.empty()) {
        cout << "No evacuation path exists between " << names[start] << " and " << names[goal] << ".\n";
    } else {
        int bfsEdges = (int)bfsPath.size() - 1;
        int dfsEdges = (int)dfsPath.size() - 1;
        cout << "BFS path length (edges): " << bfsEdges << "\n";
        cout << "DFS path length (edges): " << dfsEdges << "\n";
        cout << "Conclusion: BFS explores level-by-level, so it ALWAYS guarantees the shortest path in terms of number of edges.\n";
    }

    return 0;
}
