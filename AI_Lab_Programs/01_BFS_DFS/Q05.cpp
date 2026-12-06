/*
 * Problem 5: Municipal Water Supply Network Connectivity (DFS and BFS)
 * Description:
 *   Models water junctions and pipelines as a graph. Checks whether water can
 *   reach a target residential junction from the main water reservoir using
 *   both DFS and BFS, displays the path and visited junctions, and identifies
 *   any unreachable junctions in the network.
 */

#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>

using namespace std;

// BFS connectivity check and path finder
vector<int> bfsWater(int n, const vector<vector<int>>& adj, int start, int target, vector<int>& visitedOrder, vector<bool>& reachable) {
    reachable.assign(n, false);
    vector<int> parent(n, -1);
    queue<int> q;

    reachable[start] = true;
    q.push(start);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        visitedOrder.push_back(u);

        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i];
            if (!reachable[v]) {
                reachable[v] = true;
                parent[v] = u;
                q.push(v);
            }
        }
    }

    vector<int> path;
    if (reachable[target]) {
        for (int v = target; v != -1; v = parent[v]) {
            path.push_back(v);
        }
        reverse(path.begin(), path.end());
    }
    return path;
}

// Recursive DFS to record traversal and find path
bool dfsWater(int u, int target, const vector<vector<int>>& adj, vector<bool>& visited, vector<int>& visitedOrder, vector<int>& path, bool& targetFound) {
    visited[u] = true;
    visitedOrder.push_back(u);

    if (!targetFound) {
        path.push_back(u);
        if (u == target) {
            targetFound = true;
        }
    }

    for (size_t i = 0; i < adj[u].size(); i++) {
        int v = adj[u][i];
        if (!visited[v]) {
            dfsWater(v, target, adj, visited, visitedOrder, path, targetFound);
        }
    }

    if (!targetFound) {
        path.pop_back();
    }
    return targetFound;
}

void printList(const vector<int>& list, const vector<string>& names) {
    if (list.empty()) {
        cout << "None";
        return;
    }
    for (size_t i = 0; i < list.size(); i++) {
        cout << names[list[i]];
        if (i + 1 < list.size()) cout << " -> ";
    }
}

int main() {
    cout << "====================================================\n";
    cout << " Q05: Municipal Water Supply Network (DFS & BFS)\n";
    cout << "====================================================\n";
    cout << "1. Use built-in sample water network\n";
    cout << "2. Enter custom water network\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    int n = 0, reservoir = 0, target = 0;
    vector<string> junctions;
    vector<vector<int>> adj;

    if (choice == 1) {
        // Note: Junctions 6 and 7 are disconnected to demonstrate unreachable detection
        n = 8;
        junctions = {
            "Main_Reservoir", "Pump_Station", "North_Junction", "East_Junction",
            "Central_Tank", "Residential_Area", "Isolated_Zone_A", "Isolated_Zone_B"
        };
        adj.assign(n, vector<int>());
        auto addPipe = [&](int u, int v) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        };
        addPipe(0, 1);
        addPipe(1, 2);
        addPipe(1, 3);
        addPipe(2, 4);
        addPipe(3, 4);
        addPipe(4, 5);
        addPipe(6, 7); // Disconnected component

        reservoir = 0;
        target = 5;
    } else {
        cout << "Enter number of junctions (>= 2): ";
        while (!(cin >> n) || n < 2) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Enter >= 2: ";
        }
        junctions.resize(n);
        adj.assign(n, vector<int>());

        for (int i = 0; i < n; i++) {
            cout << "Junction " << i << " name: ";
            cin >> junctions[i];
        }

        int m;
        cout << "Enter number of pipelines: ";
        while (!(cin >> m) || m < 0) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input: ";
        }
        for (int i = 0; i < m; i++) {
            int u, v;
            cout << "Pipeline " << i + 1 << " (u v): ";
            cin >> u >> v;
            if (u < 0 || u >= n || v < 0 || v >= n) {
                cout << "Invalid junction index. Re-enter.\n";
                i--;
                continue;
            }
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        cout << "Enter Main Reservoir index: ";
        while (!(cin >> reservoir) || reservoir < 0 || reservoir >= n) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid index: ";
        }
        cout << "Enter Target Residential Area index: ";
        while (!(cin >> target) || target < 0 || target >= n) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid index: ";
        }
    }

    // Run BFS (also determines full reachability from reservoir)
    vector<int> bfsVisited;
    vector<bool> reachable;
    vector<int> bfsPath = bfsWater(n, adj, reservoir, target, bfsVisited, reachable);

    // Run DFS
    vector<bool> dfsVisFlag(n, false);
    vector<int> dfsVisited, dfsPath;
    bool targetFound = false;
    dfsWater(reservoir, target, adj, dfsVisFlag, dfsVisited, dfsPath, targetFound);

    cout << "\n--- Connectivity Result ---\n";
    if (reachable[target]) {
        cout << "Water CAN reach " << junctions[target] << " from " << junctions[reservoir] << ".\n";
    } else {
        cout << "Water CANNOT reach " << junctions[target] << " from " << junctions[reservoir] << ".\n";
    }

    cout << "\n--- BFS Results ---\n";
    cout << "Visited junctions: ";
    printList(bfsVisited, junctions);
    cout << "\nPath found (BFS) : ";
    printList(bfsPath, junctions);

    cout << "\n\n--- DFS Results ---\n";
    cout << "Visited junctions: ";
    printList(dfsVisited, junctions);
    cout << "\nPath found (DFS) : ";
    printList(dfsPath, junctions);

    cout << "\n\n--- Unreachable Junctions from " << junctions[reservoir] << " ---\n";
    bool anyUnreachable = false;
    for (int i = 0; i < n; i++) {
        if (!reachable[i]) {
            cout << "- " << junctions[i] << " (Index " << i << ")\n";
            anyUnreachable = true;
        }
    }
    if (!anyUnreachable) {
        cout << "All junctions are reachable from the main reservoir.\n";
    }

    return 0;
}
