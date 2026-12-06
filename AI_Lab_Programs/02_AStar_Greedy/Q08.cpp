/*
 * Problem 8: Tourist Route Recommendation System using Greedy Best First Search
 * Description:
 *   Recommends a route from a tourist's hotel to a destination using Greedy
 *   Best First Search (expands the node with the smallest heuristic h(n)).
 *   Displays Open List and Closed List after each step and prints the final
 *   route and total road distance.
 */

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>

using namespace std;

struct Road {
    int to;
    double distance;
};

struct OpenNode {
    int id;
    double h;
};

int main() {
    cout << "====================================================\n";
    cout << " Q08: Tourist Route (Greedy Best First Search)\n";
    cout << "====================================================\n";
    cout << "1. Use built-in sample tourist city map\n";
    cout << "2. Enter custom tourist locations\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    int n = 0, start = 0, goal = 0;
    vector<string> places;
    vector<double> h;
    vector<vector<Road>> adj;

    if (choice == 1) {
        n = 7;
        places = {"Hotel", "Old_Town", "Museum", "Botanical_Garden", "River_Bridge", "Art_Gallery", "Hill_Fort"};
        h      = {12.0, 9.0, 8.0, 5.0, 4.0, 3.0, 0.0};
        adj.assign(n, vector<Road>());
        auto addRoad = [&](int u, int v, double d) {
            adj[u].push_back({v, d});
            adj[v].push_back({u, d});
        };
        addRoad(0, 1, 3.0);
        addRoad(0, 2, 4.5);
        addRoad(1, 3, 4.0);
        addRoad(1, 4, 6.0);
        addRoad(2, 4, 4.0);
        addRoad(2, 5, 5.5);
        addRoad(3, 6, 5.5);
        addRoad(4, 6, 4.2);
        addRoad(5, 6, 3.5);
        start = 0;
        goal = 6;
    } else {
        cout << "Enter number of tourist locations (>= 2): ";
        while (!(cin >> n) || n < 2) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input: ";
        }
        places.resize(n);
        h.resize(n);
        adj.assign(n, vector<Road>());
        for (int i = 0; i < n; i++) {
            cout << "Place " << i << " name and heuristic h(n): ";
            cin >> places[i] >> h[i];
        }
        int m;
        cout << "Enter number of connecting roads: ";
        cin >> m;
        for (int i = 0; i < m; i++) {
            int u, v;
            double d;
            cout << "Road " << i + 1 << " (u v distance): ";
            cin >> u >> v >> d;
            if (u < 0 || u >= n || v < 0 || v >= n || d <= 0) {
                cout << "Invalid road. Re-enter.\n";
                i--;
                continue;
            }
            adj[u].push_back({v, d});
            adj[v].push_back({u, d});
        }
        cout << "Enter Hotel (start) index and Destination (goal) index: ";
        cin >> start >> goal;
    }

    vector<bool> visited(n, false);
    vector<bool> inOpen(n, false);
    vector<int> parent(n, -1);
    vector<double> edgeCost(n, 0.0);
    vector<int> closedList;
    vector<OpenNode> openList;

    openList.push_back({start, h[start]});
    inOpen[start] = true;

    int iter = 0;
    bool found = false;

    cout << "\n--- Greedy Best First Search Trace ---\n";
    while (!openList.empty()) {
        iter++;
        // Pick node with minimum heuristic h(n)
        int bestIdx = 0;
        for (size_t i = 1; i < openList.size(); i++) {
            if (openList[i].h < openList[bestIdx].h) {
                bestIdx = (int)i;
            }
        }

        OpenNode curr = openList[bestIdx];
        openList.erase(openList.begin() + bestIdx);
        visited[curr.id] = true;
        closedList.push_back(curr.id);

        if (curr.id == goal) {
            found = true;
        } else {
            for (size_t i = 0; i < adj[curr.id].size(); i++) {
                int nxt = adj[curr.id][i].to;
                double d = adj[curr.id][i].distance;
                if (!visited[nxt] && !inOpen[nxt]) {
                    inOpen[nxt] = true;
                    parent[nxt] = curr.id;
                    edgeCost[nxt] = d;
                    openList.push_back({nxt, h[nxt]});
                }
            }
        }

        cout << "Iteration " << iter << ":\n  Open List  : ";
        if (openList.empty()) cout << "[Empty]";
        for (size_t i = 0; i < openList.size(); i++) {
            cout << places[openList[i].id] << "(h=" << fixed << setprecision(1) << openList[i].h << ")";
            if (i + 1 < openList.size()) cout << ", ";
        }
        cout << "\n  Closed List: ";
        for (size_t i = 0; i < closedList.size(); i++) {
            cout << places[closedList[i]];
            if (i + 1 < closedList.size()) cout << ", ";
        }
        cout << "\n\n";

        if (found) break;
    }

    if (!found) {
        cout << "No route found.\n";
        return 0;
    }

    vector<int> route;
    double totalDist = 0.0;
    for (int v = goal; v != -1; v = parent[v]) {
        route.push_back(v);
        if (parent[v] != -1) totalDist += edgeCost[v];
    }
    reverse(route.begin(), route.end());

    cout << "=== Greedy Best First Recommended Route ===\n";
    for (size_t i = 0; i < route.size(); i++) {
        cout << places[route[i]];
        if (i + 1 < route.size()) cout << " -> ";
    }
    cout << "\nTotal Route Distance: " << fixed << setprecision(1) << totalDist << " km\n";

    return 0;
}
