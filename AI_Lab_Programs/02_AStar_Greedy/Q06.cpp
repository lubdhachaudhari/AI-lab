/*
 * Problem 6: Smart City Navigation System & Warehouse Robot Grid using A* Search
 * Description:
 *   Demonstrates A* Search for:
 *     1) Smart City Navigation System: road network with travel distances and
 *        estimated straight-line distances to destination.
 *     2) Autonomous Warehouse Robot: 2D grid navigation avoiding obstacles.
 *   Displays Open List and Closed List after every iteration and outputs the
 *   final optimal route/grid path and cost.
 */

#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <iomanip>

using namespace std;

struct RoadEdge {
    int to;
    double dist;
};

struct OpenEntry {
    int id;
    double g;
    double h;
    double f;
};

// ---------------- Mode 1: Smart City Graph A* ----------------
void runSmartCityAStar() {
    cout << "\n--- Smart City Navigation System (A* Search) ---\n";
    cout << "1. Use built-in sample city map\n";
    cout << "2. Enter custom city map\n";
    cout << "Enter choice: ";
    int subChoice;
    while (!(cin >> subChoice) || (subChoice != 1 && subChoice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    int n = 0, start = 0, goal = 0;
    vector<string> names;
    vector<double> hEst;
    vector<vector<RoadEdge>> adj;

    if (subChoice == 1) {
        n = 6;
        names = {"CityCenter(S)", "TechPark", "Mall", "University", "Station", "Airport(G)"};
        hEst  = {14.0, 10.0, 11.0, 6.0, 4.0, 0.0};
        adj.assign(n, vector<RoadEdge>());
        auto addRoad = [&](int u, int v, double d) {
            adj[u].push_back({v, d});
            adj[v].push_back({u, d});
        };
        addRoad(0, 1, 4.0);
        addRoad(0, 2, 3.0);
        addRoad(1, 3, 5.0);
        addRoad(2, 3, 6.0);
        addRoad(2, 4, 8.0);
        addRoad(3, 5, 6.0);
        addRoad(4, 5, 4.5);
        start = 0;
        goal = 5;
    } else {
        cout << "Enter number of locations (>= 2): ";
        while (!(cin >> n) || n < 2) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input: ";
        }
        names.resize(n);
        hEst.resize(n);
        adj.assign(n, vector<RoadEdge>());
        for (int i = 0; i < n; i++) {
            cout << "Location " << i << " name and straight-line heuristic to goal: ";
            cin >> names[i] >> hEst[i];
        }
        int m;
        cout << "Enter number of roads: ";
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
        cout << "Enter start index and goal index: ";
        cin >> start >> goal;
    }

    const double INF = 1e18;
    vector<double> g(n, INF);
    vector<int> parent(n, -1);
    vector<bool> closed(n, false);
    vector<int> closedList;
    vector<OpenEntry> openList;

    g[start] = 0.0;
    openList.push_back({start, 0.0, hEst[start], hEst[start]});

    int iter = 0;
    bool found = false;

    while (!openList.empty()) {
        iter++;
        int bestIdx = 0;
        for (size_t i = 1; i < openList.size(); i++) {
            if (openList[i].f < openList[bestIdx].f) bestIdx = (int)i;
        }
        OpenEntry curr = openList[bestIdx];
        openList.erase(openList.begin() + bestIdx);

        if (!closed[curr.id]) {
            closed[curr.id] = true;
            closedList.push_back(curr.id);

            if (curr.id == goal) {
                cout << "Iteration " << iter << ":\n  Open List  : ";
                for (size_t i = 0; i < openList.size(); i++)
                    cout << names[openList[i].id] << "(f=" << openList[i].f << ") ";
                if (openList.empty()) cout << "[Empty]";
                cout << "\n  Closed List: ";
                for (size_t i = 0; i < closedList.size(); i++)
                    cout << names[closedList[i]] << " ";
                cout << "\n\n";
                found = true;
                break;
            }

            for (size_t i = 0; i < adj[curr.id].size(); i++) {
                int nxt = adj[curr.id][i].to;
                double w = adj[curr.id][i].dist;
                if (closed[nxt]) continue;
                double tg = g[curr.id] + w;
                if (tg < g[nxt]) {
                    g[nxt] = tg;
                    parent[nxt] = curr.id;
                    double f = tg + hEst[nxt];
                    bool updated = false;
                    for (size_t j = 0; j < openList.size(); j++) {
                        if (openList[j].id == nxt) {
                            openList[j].g = tg;
                            openList[j].h = hEst[nxt];
                            openList[j].f = f;
                            updated = true;
                            break;
                        }
                    }
                    if (!updated) openList.push_back({nxt, tg, hEst[nxt], f});
                }
            }
        }

        cout << "Iteration " << iter << ":\n  Open List  : ";
        if (openList.empty()) cout << "[Empty]";
        for (size_t i = 0; i < openList.size(); i++)
            cout << names[openList[i].id] << "(g=" << openList[i].g << ",h=" << openList[i].h << ",f=" << openList[i].f << ") ";
        cout << "\n  Closed List: ";
        for (size_t i = 0; i < closedList.size(); i++)
            cout << names[closedList[i]] << " ";
        cout << "\n\n";
    }

    if (!found) {
        cout << "No route found.\n";
        return;
    }

    vector<int> path;
    for (int v = goal; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());

    cout << "Optimal City Route: ";
    for (size_t i = 0; i < path.size(); i++) {
        cout << names[path[i]];
        if (i + 1 < path.size()) cout << " -> ";
    }
    cout << "\nTotal Distance: " << g[goal] << " km\n";
}

// ---------------- Mode 2: Warehouse Grid A* ----------------
void runWarehouseGridAStar() {
    cout << "\n--- Autonomous Warehouse Robot Grid (A* Search) ---\n";
    int rows = 5, cols = 5;
    vector<vector<int>> grid = {
        {0, 0, 0, 1, 0},
        {1, 1, 0, 1, 0},
        {0, 0, 0, 0, 0},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0}
    };
    int sr = 0, sc = 0, gr = 4, gc = 4;

    auto idx = [&](int r, int c) { return r * cols + c; };
    int total = rows * cols;
    vector<double> g(total, 1e18);
    vector<int> parent(total, -1);
    vector<bool> closed(total, false);
    vector<int> closedList;
    vector<OpenEntry> openList;

    auto manhattan = [&](int r, int c) { return (double)(abs(r - gr) + abs(c - gc)); };

    int startId = idx(sr, sc), goalId = idx(gr, gc);
    g[startId] = 0;
    openList.push_back({startId, 0, manhattan(sr, sc), manhattan(sr, sc)});

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    int iter = 0;
    bool found = false;

    while (!openList.empty()) {
        iter++;
        int best = 0;
        for (size_t i = 1; i < openList.size(); i++) {
            if (openList[i].f < openList[best].f) best = (int)i;
        }
        OpenEntry cur = openList[best];
        openList.erase(openList.begin() + best);

        int r = cur.id / cols, c = cur.id % cols;
        if (!closed[cur.id]) {
            closed[cur.id] = true;
            closedList.push_back(cur.id);
            if (cur.id == goalId) {
                found = true;
            } else {
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr < 0 || nr >= rows || nc < 0 || nc >= cols || grid[nr][nc] == 1) continue;
                    int nid = idx(nr, nc);
                    if (closed[nid]) continue;
                    double tg = g[cur.id] + 1.0;
                    if (tg < g[nid]) {
                        g[nid] = tg;
                        parent[nid] = cur.id;
                        double h = manhattan(nr, nc);
                        double f = tg + h;
                        bool upd = false;
                        for (size_t j = 0; j < openList.size(); j++) {
                            if (openList[j].id == nid) {
                                openList[j] = {nid, tg, h, f};
                                upd = true;
                                break;
                            }
                        }
                        if (!upd) openList.push_back({nid, tg, h, f});
                    }
                }
            }
        }

        cout << "Iter " << iter << " | Open: ";
        for (size_t i = 0; i < openList.size(); i++)
            cout << "(" << openList[i].id / cols << "," << openList[i].id % cols << ",f=" << openList[i].f << ") ";
        cout << "| Closed: ";
        for (size_t i = 0; i < closedList.size(); i++)
            cout << "(" << closedList[i] / cols << "," << closedList[i] % cols << ") ";
        cout << "\n";

        if (found) break;
    }

    if (!found) {
        cout << "No collision-free path found.\n";
        return;
    }

    vector<vector<char>> disp(rows, vector<char>(cols, '.'));
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            if (grid[r][c] == 1) disp[r][c] = '#';

    for (int v = goalId; v != -1; v = parent[v]) {
        disp[v / cols][v % cols] = '*';
    }
    disp[sr][sc] = 'S';
    disp[gr][gc] = 'G';

    cout << "\nWarehouse Grid with Optimal Path (*):\n";
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) cout << disp[r][c] << ' ';
        cout << "\n";
    }
    cout << "Optimal Path Cost: " << g[goalId] << " steps\n";
}

int main() {
    cout << "====================================================\n";
    cout << " Q06: Smart City & Warehouse Navigation (A* Search)\n";
    cout << "====================================================\n";
    cout << "1. Smart City Navigation System (Graph A*)\n";
    cout << "2. Autonomous Warehouse Robot (Grid A*)\n";
    cout << "Enter choice (1 or 2): ";

    int mode;
    while (!(cin >> mode) || (mode != 1 && mode != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    if (mode == 1) runSmartCityAStar();
    else runWarehouseGridAStar();

    return 0;
}
