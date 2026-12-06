/*
 * Problem 60: Autonomous Robot 6x6 Warehouse Navigation using Best First Search
 * Description:
 *   6x6 warehouse grid where 0=free cell, 1=obstacle, S=start, G=goal.
 *   Robot moves in 4 directions (up, down, left, right).
 *   Implements Greedy Best First Search prioritizing cells with minimum
 *   Manhattan heuristic distance h(n) to the goal.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

const int N = 6;

struct CellH {
    int r, c;
    int h;
};

int main() {
    cout << "====================================================\n";
    cout << " Q60: 6x6 Warehouse Robot (Best First Search)\n";
    cout << "====================================================\n";
    cout << "1. Use built-in 6x6 warehouse grid\n";
    cout << "2. Enter custom 6x6 grid (0=free, 1=obstacle, S=start, G=goal)\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    int grid[N][N] = {
        {0, 0, 1, 0, 0, 0},
        {0, 1, 1, 0, 1, 0},
        {0, 0, 0, 0, 1, 0},
        {1, 1, 0, 1, 1, 0},
        {0, 0, 0, 0, 0, 0},
        {0, 1, 1, 0, 1, 0}
    };
    int sr = 0, sc = 0, gr = 5, gc = 5;

    if (choice == 2) {
        cout << "Enter 6x6 grid tokens (0, 1, S, G) separated by spaces:\n";
        for (int r = 0; r < N; r++) {
            for (int c = 0; c < N; c++) {
                char tok;
                cin >> tok;
                if (tok == 'S' || tok == 's') { sr = r; sc = c; grid[r][c] = 0; }
                else if (tok == 'G' || tok == 'g') { gr = r; gc = c; grid[r][c] = 0; }
                else if (tok == '1') grid[r][c] = 1;
                else grid[r][c] = 0;
            }
        }
    }

    bool visited[N][N] = {false};
    bool inOpen[N][N] = {false};
    pair<int, int> parent[N][N];
    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++)
            parent[r][c] = {-1, -1};

    auto manhattan = [&](int r, int c) { return abs(r - gr) + abs(c - gc); };

    vector<CellH> openList;
    vector<pair<int, int>> closedList;
    openList.push_back({sr, sc, manhattan(sr, sc)});
    inOpen[sr][sc] = true;

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    int iter = 0;
    bool found = false;

    cout << "\n--- Best First Search Trace ---\n";
    while (!openList.empty()) {
        iter++;
        int bestIdx = 0;
        for (size_t i = 1; i < openList.size(); i++) {
            if (openList[i].h < openList[bestIdx].h) bestIdx = (int)i;
        }
        CellH cur = openList[bestIdx];
        openList.erase(openList.begin() + bestIdx);
        visited[cur.r][cur.c] = true;
        closedList.push_back({cur.r, cur.c});

        if (cur.r == gr && cur.c == gc) {
            found = true;
        } else {
            for (int d = 0; d < 4; d++) {
                int nr = cur.r + dr[d], nc = cur.c + dc[d];
                if (nr < 0 || nr >= N || nc < 0 || nc >= N) continue;
                if (grid[nr][nc] == 1 || visited[nr][nc] || inOpen[nr][nc]) continue;
                inOpen[nr][nc] = true;
                parent[nr][nc] = {cur.r, cur.c};
                openList.push_back({nr, nc, manhattan(nr, nc)});
            }
        }

        cout << "Iter " << iter << " | Open: ";
        if (openList.empty()) cout << "[Empty]";
        for (size_t i = 0; i < openList.size(); i++) {
            cout << "(" << openList[i].r << "," << openList[i].c << ",h=" << openList[i].h << ") ";
        }
        cout << "\n         Closed: ";
        for (size_t i = 0; i < closedList.size(); i++) {
            cout << "(" << closedList[i].first << "," << closedList[i].second << ") ";
        }
        cout << "\n";

        if (found) break;
    }

    if (!found) {
        cout << "\nNo path found from S to G.\n";
        return 0;
    }

    vector<pair<int, int>> path;
    pair<int, int> curr = {gr, gc};
    while (curr.first != -1) {
        path.push_back(curr);
        curr = parent[curr.first][curr.second];
    }
    reverse(path.begin(), path.end());

    char disp[N][N];
    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++)
            disp[r][c] = (grid[r][c] == 1) ? '1' : '0';

    for (size_t i = 0; i < path.size(); i++) disp[path[i].first][path[i].second] = '*';
    disp[sr][sc] = 'S';
    disp[gr][gc] = 'G';

    cout << "\n=== Warehouse 6x6 Grid with Best-First Path (*) ===\n";
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) cout << disp[r][c] << " ";
        cout << "\n";
    }
    cout << "Path: ";
    for (size_t i = 0; i < path.size(); i++) {
        cout << "(" << path[i].first << "," << path[i].second << ")";
        if (i + 1 < path.size()) cout << " -> ";
    }
    cout << "\nTotal Steps: " << (path.size() - 1) << "\n";

    return 0;
}
