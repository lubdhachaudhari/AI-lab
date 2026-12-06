/*
 * Problem 4: Hospital Delivery Robot Navigation using BFS and DFS
 * Description:
 *   A delivery robot must transport medicines from the pharmacy to a patient's
 *   room inside a hospital modeled as an undirected graph (wards, corridors,
 *   lifts, reception). Implements BFS and DFS, displays visited locations,
 *   final route, and compares the number of nodes explored by both algorithms.
 */

#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>

using namespace std;

// BFS to find shortest route by hops
vector<int> bfsHospital(int n, const vector<vector<int>>& adj, int start, int goal, vector<int>& visitedOrder) {
    vector<bool> visited(n, false);
    vector<int> parent(n, -1);
    queue<int> q;

    visited[start] = true;
    q.push(start);
    bool found = false;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        visitedOrder.push_back(u);

        if (u == goal) {
            found = true;
            break;
        }

        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i];
            if (!visited[v]) {
                visited[v] = true;
                parent[v] = u;
                q.push(v);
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

// Recursive DFS helper
bool dfsHelper(int u, int goal, const vector<vector<int>>& adj, vector<bool>& visited, vector<int>& visitedOrder, vector<int>& path) {
    visited[u] = true;
    visitedOrder.push_back(u);
    path.push_back(u);

    if (u == goal) {
        return true;
    }

    for (size_t i = 0; i < adj[u].size(); i++) {
        int v = adj[u][i];
        if (!visited[v]) {
            if (dfsHelper(v, goal, adj, visited, visitedOrder, path)) {
                return true;
            }
        }
    }

    path.pop_back();
    return false;
}

void printPath(const vector<int>& nodes, const vector<string>& names) {
    if (nodes.empty()) {
        cout << "No route found";
        return;
    }
    for (size_t i = 0; i < nodes.size(); i++) {
        cout << names[nodes[i]];
        if (i + 1 < nodes.size()) cout << " -> ";
    }
}

int main() {
    cout << "====================================================\n";
    cout << " Q04: Hospital Delivery Robot (BFS vs DFS)\n";
    cout << "====================================================\n";
    cout << "1. Use built-in sample hospital map\n";
    cout << "2. Enter custom hospital map\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    int n = 0, start = 0, goal = 0;
    vector<string> locations;
    vector<vector<int>> adj;

    if (choice == 1) {
        n = 8;
        locations = {
            "Pharmacy", "Reception", "Main_Corridor", "Lift_A",
            "ICU_Ward", "General_Ward", "Corridor_B", "Patient_Room_302"
        };
        adj.assign(n, vector<int>());
        auto connect = [&](int u, int v) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        };
        connect(0, 1);
        connect(0, 2);
        connect(1, 3);
        connect(2, 4);
        connect(2, 5);
        connect(3, 6);
        connect(4, 6);
        connect(5, 7);
        connect(6, 7);

        start = 0; // Pharmacy
        goal = 7;  // Patient_Room_302
    } else {
        cout << "Enter number of hospital locations (>= 2): ";
        while (!(cin >> n) || n < 2) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Enter >= 2: ";
        }
        locations.resize(n);
        adj.assign(n, vector<int>());

        for (int i = 0; i < n; i++) {
            cout << "Location " << i << " name: ";
            cin >> locations[i];
        }

        int m;
        cout << "Enter number of connections: ";
        while (!(cin >> m) || m < 0) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input: ";
        }
        for (int i = 0; i < m; i++) {
            int u, v;
            cout << "Connection " << i + 1 << " (u v): ";
            cin >> u >> v;
            if (u < 0 || u >= n || v < 0 || v >= n) {
                cout << "Invalid node indices. Re-enter.\n";
                i--;
                continue;
            }
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        cout << "Enter Pharmacy node index: ";
        while (!(cin >> start) || start < 0 || start >= n) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid index: ";
        }
        cout << "Enter Patient Room node index: ";
        while (!(cin >> goal) || goal < 0 || goal >= n) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid index: ";
        }
    }

    vector<int> bfsVisited, dfsVisited, dfsPath;
    vector<int> bfsPath = bfsHospital(n, adj, start, goal, bfsVisited);

    vector<bool> visited(n, false);
    dfsHelper(start, goal, adj, visited, dfsVisited, dfsPath);

    cout << "\n--- BFS Robot Navigation ---\n";
    cout << "Visited locations   : ";
    printPath(bfsVisited, locations);
    cout << "\nFinal route         : ";
    printPath(bfsPath, locations);
    cout << "\nNodes explored (BFS): " << bfsVisited.size() << "\n";

    cout << "\n--- DFS Robot Navigation ---\n";
    cout << "Visited locations   : ";
    printPath(dfsVisited, locations);
    cout << "\nFinal route         : ";
    printPath(dfsPath, locations);
    cout << "\nNodes explored (DFS): " << dfsVisited.size() << "\n";

    cout << "\n--- Exploration Comparison ---\n";
    if (bfsVisited.size() < dfsVisited.size()) {
        cout << "BFS explored fewer nodes (" << bfsVisited.size() << " vs " << dfsVisited.size() << ").\n";
    } else if (dfsVisited.size() < bfsVisited.size()) {
        cout << "DFS explored fewer nodes (" << dfsVisited.size() << " vs " << bfsVisited.size() << ").\n";
    } else {
        cout << "Both algorithms explored the same number of nodes (" << bfsVisited.size() << ").\n";
    }

    return 0;
}
