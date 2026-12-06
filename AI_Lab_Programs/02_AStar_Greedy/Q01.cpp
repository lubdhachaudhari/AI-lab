/*
 * Problem 1: Emergency Ambulance Dispatch using Heuristic Search (A* Search)
 * Description:
 *   A city road network is represented as a weighted, undirected graph G = (V, E),
 *   where vertices represent intersections with 2D GPS coordinates (xi, yi) and
 *   edges represent roads with travel times w(u, v) in minutes.
 *   An ambulance stationed at node S must reach an accident site at node G as
 *   quickly as possible using A* Search.
 *   Displays the Open List and Closed List after each iteration.
 */

#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <iomanip>

using namespace std;

// Structure to represent an intersection (node)
struct Node {
    string name;
    double x;
    double y;
};

// Structure to represent a road (edge)
struct Edge {
    int to;
    double weight;
};

// Structure for Open List entries in A*
struct OpenItem {
    int node;
    double g;
    double h;
    double f;
};

// Euclidean distance heuristic between node a and goal node g
double heuristic(const vector<Node>& nodes, int a, int goal) {
    double dx = nodes[a].x - nodes[goal].x;
    double dy = nodes[a].y - nodes[goal].y;
    return sqrt(dx * dx + dy * dy);
}

// Print Open and Closed lists clearly after each iteration
void printLists(int iter, const vector<OpenItem>& openList, const vector<int>& closedList, const vector<Node>& nodes) {
    cout << "Iteration " << iter << ":\n";
    cout << "  Open List  : ";
    if (openList.empty()) {
        cout << "[Empty]";
    } else {
        for (size_t i = 0; i < openList.size(); i++) {
            cout << nodes[openList[i].node].name
                 << "(g=" << fixed << setprecision(2) << openList[i].g
                 << ", h=" << openList[i].h
                 << ", f=" << openList[i].f << ")";
            if (i + 1 < openList.size()) cout << ", ";
        }
    }
    cout << "\n  Closed List: ";
    if (closedList.empty()) {
        cout << "[Empty]";
    } else {
        for (size_t i = 0; i < closedList.size(); i++) {
            cout << nodes[closedList[i]].name;
            if (i + 1 < closedList.size()) cout << ", ";
        }
    }
    cout << "\n\n";
}

// A* Search implementation
void aStarSearch(int n, const vector<Node>& nodes, const vector<vector<Edge>>& adj, int start, int goal) {
    const double INF = 1e18;
    vector<double> gScore(n, INF);
    vector<int> parent(n, -1);
    vector<bool> inClosed(n, false);
    vector<int> closedList;
    vector<OpenItem> openList;

    gScore[start] = 0.0;
    double hStart = heuristic(nodes, start, goal);
    openList.push_back({start, 0.0, hStart, hStart});

    int iteration = 0;
    bool found = false;

    cout << "\n--- A* Search Execution Trace ---\n";
    while (!openList.empty()) {
        iteration++;

        // Find node in Open List with smallest f = g + h
        int bestIdx = 0;
        for (size_t i = 1; i < openList.size(); i++) {
            if (openList[i].f < openList[bestIdx].f) {
                bestIdx = (int)i;
            }
        }

        OpenItem current = openList[bestIdx];
        openList.erase(openList.begin() + bestIdx);

        if (inClosed[current.node]) {
            printLists(iteration, openList, closedList, nodes);
            continue;
        }

        inClosed[current.node] = true;
        closedList.push_back(current.node);

        if (current.node == goal) {
            printLists(iteration, openList, closedList, nodes);
            found = true;
            break;
        }

        // Relax all outgoing edges
        for (size_t i = 0; i < adj[current.node].size(); i++) {
            int nextNode = adj[current.node][i].to;
            double weight = adj[current.node][i].weight;

            if (inClosed[nextNode]) continue;

            double tentativeG = gScore[current.node] + weight;
            if (tentativeG < gScore[nextNode]) {
                gScore[nextNode] = tentativeG;
                parent[nextNode] = current.node;
                double h = heuristic(nodes, nextNode, goal);
                double f = tentativeG + h;

                // Update if already in openList, else insert
                bool updated = false;
                for (size_t j = 0; j < openList.size(); j++) {
                    if (openList[j].node == nextNode) {
                        openList[j].g = tentativeG;
                        openList[j].h = h;
                        openList[j].f = f;
                        updated = true;
                        break;
                    }
                }
                if (!updated) {
                    openList.push_back({nextNode, tentativeG, h, f});
                }
            }
        }

        printLists(iteration, openList, closedList, nodes);
    }

    if (!found) {
        cout << "No route found from " << nodes[start].name << " to " << nodes[goal].name << ".\n";
        return;
    }

    // Reconstruct optimal path
    vector<int> path;
    for (int v = goal; v != -1; v = parent[v]) {
        path.push_back(v);
    }
    reverse(path.begin(), path.end());

    cout << "=== Optimal Ambulance Dispatch Route ===\n";
    cout << "Path: ";
    for (size_t i = 0; i < path.size(); i++) {
        cout << nodes[path[i]].name;
        if (i + 1 < path.size()) cout << " -> ";
    }
    cout << "\nTotal Travel Time: " << fixed << setprecision(2) << gScore[goal] << " minutes\n";
}

int main() {
    int choice = 0;
    cout << "====================================================\n";
    cout << " Q01: Emergency Ambulance Dispatch (A* Search)\n";
    cout << "====================================================\n";
    cout << "1. Use built-in sample city road network\n";
    cout << "2. Enter custom road network\n";
    cout << "Enter your choice (1 or 2): ";

    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Please enter 1 or 2: ";
    }

    int n = 0, m = 0, start = 0, goal = 0;
    vector<Node> nodes;
    vector<vector<Edge>> adj;

    if (choice == 1) {
        // Sample city intersections with (x, y) GPS coordinates
        n = 7;
        nodes = {
            {"Hospital(S)", 0.0, 0.0},
            {"Junction_A",  2.0, 1.0},
            {"Junction_B",  1.0, 3.0},
            {"Junction_C",  4.0, 2.0},
            {"Junction_D",  3.0, 5.0},
            {"Junction_E",  6.0, 3.0},
            {"Accident(G)", 7.0, 5.0}
        };
        adj.assign(n, vector<Edge>());

        auto addRoad = [&](int u, int v, double w) {
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        };

        addRoad(0, 1, 3.0);
        addRoad(0, 2, 4.0);
        addRoad(1, 3, 2.5);
        addRoad(1, 2, 2.8);
        addRoad(2, 4, 3.5);
        addRoad(3, 4, 3.2);
        addRoad(3, 5, 2.5);
        addRoad(4, 6, 4.5);
        addRoad(5, 6, 2.8);

        start = 0;
        goal = 6;
    } else {
        cout << "Enter number of intersections (nodes >= 2): ";
        while (!(cin >> n) || n < 2) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid number. Enter nodes >= 2: ";
        }

        nodes.resize(n);
        adj.assign(n, vector<Edge>());

        for (int i = 0; i < n; i++) {
            cout << "Intersection " << i << " name, x, y: ";
            cin >> nodes[i].name >> nodes[i].x >> nodes[i].y;
        }

        cout << "Enter number of roads (edges): ";
        while (!(cin >> m) || m < 0) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid number. Enter edges >= 0: ";
        }

        for (int i = 0; i < m; i++) {
            int u, v;
            double w;
            cout << "Road " << i + 1 << " (u v travel_time_minutes, 0-based indices): ";
            cin >> u >> v >> w;
            if (u < 0 || u >= n || v < 0 || v >= n || w <= 0) {
                cout << "Invalid road data! Please re-enter.\n";
                i--;
                continue;
            }
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }

        cout << "Enter Ambulance Start node index (0 to " << n - 1 << "): ";
        while (!(cin >> start) || start < 0 || start >= n) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid index. Re-enter start: ";
        }

        cout << "Enter Accident Site Goal node index (0 to " << n - 1 << "): ";
        while (!(cin >> goal) || goal < 0 || goal >= n) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid index. Re-enter goal: ";
        }
    }

    aStarSearch(n, nodes, adj, start, goal);
    return 0;
}
