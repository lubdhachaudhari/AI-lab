/*
 * Problem 7: Tourist Route Recommendation System using A* Search
 * Description:
 *   Finds the optimal route from a tourist's hotel to a destination city
 *   attraction using A* Search. Displays Open List and Closed List after
 *   each iteration, along with the final recommended route and distance.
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
    double g;
    double h;
    double f;
};

void printIteration(int iter, const vector<OpenNode>& openList, const vector<int>& closedList, const vector<string>& places) {
    cout << "Iteration " << iter << ":\n";
    cout << "  Open List  : ";
    if (openList.empty()) {
        cout << "[Empty]";
    } else {
        for (size_t i = 0; i < openList.size(); i++) {
            cout << places[openList[i].id]
                 << "(g=" << fixed << setprecision(1) << openList[i].g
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
            cout << places[closedList[i]];
            if (i + 1 < closedList.size()) cout << ", ";
        }
    }
    cout << "\n\n";
}

int main() {
    cout << "====================================================\n";
    cout << " Q07: Tourist Route Recommendation (A* Search)\n";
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
            cout << "Place " << i << " name and heuristic distance to destination: ";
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

    const double INF = 1e18;
    vector<double> gScore(n, INF);
    vector<int> parent(n, -1);
    vector<bool> closed(n, false);
    vector<int> closedList;
    vector<OpenNode> openList;

    gScore[start] = 0.0;
    openList.push_back({start, 0.0, h[start], h[start]});

    int iter = 0;
    bool found = false;

    cout << "\n--- A* Tourist Route Trace ---\n";
    while (!openList.empty()) {
        iter++;
        int bestIdx = 0;
        for (size_t i = 1; i < openList.size(); i++) {
            if (openList[i].f < openList[bestIdx].f) bestIdx = (int)i;
        }
        OpenNode curr = openList[bestIdx];
        openList.erase(openList.begin() + bestIdx);

        if (closed[curr.id]) {
            printIteration(iter, openList, closedList, places);
            continue;
        }

        closed[curr.id] = true;
        closedList.push_back(curr.id);

        if (curr.id == goal) {
            printIteration(iter, openList, closedList, places);
            found = true;
            break;
        }

        for (size_t i = 0; i < adj[curr.id].size(); i++) {
            int nxt = adj[curr.id][i].to;
            double dist = adj[curr.id][i].distance;
            if (closed[nxt]) continue;
            double tg = gScore[curr.id] + dist;
            if (tg < gScore[nxt]) {
                gScore[nxt] = tg;
                parent[nxt] = curr.id;
                double f = tg + h[nxt];
                bool updated = false;
                for (size_t j = 0; j < openList.size(); j++) {
                    if (openList[j].id == nxt) {
                        openList[j] = {nxt, tg, h[nxt], f};
                        updated = true;
                        break;
                    }
                }
                if (!updated) openList.push_back({nxt, tg, h[nxt], f});
            }
        }
        printIteration(iter, openList, closedList, places);
    }

    if (!found) {
        cout << "No route found from " << places[start] << " to " << places[goal] << ".\n";
        return 0;
    }

    vector<int> route;
    for (int v = goal; v != -1; v = parent[v]) route.push_back(v);
    reverse(route.begin(), route.end());

    cout << "=== Recommended Tourist Route ===\n";
    for (size_t i = 0; i < route.size(); i++) {
        cout << places[route[i]];
        if (i + 1 < route.size()) cout << " -> ";
    }
    cout << "\nTotal Travelling Distance: " << fixed << setprecision(1) << gScore[goal] << " km\n";

    return 0;
}
