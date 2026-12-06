/*
 * Problem 59: Autonomous Robot 6x6 Warehouse Navigation using A* Search
 * Description:
 *   6x6 warehouse grid where 0=free cell, 1=obstacle, S=start, G=goal.
 *   Robot moves in 4 directions (up, down, left, right).
 *   Implements A* Search with Manhattan distance heuristic, displays Open and
 *   Closed lists after every iteration, and shows the final path on the grid.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

const int N = 6;

struct CellNode {
    int r, c;
    int g, h, f;
};

int main() {
    cout << "====================================================\n";
    cout << " Q59: 6x6 Warehouse Robot Navigation (A* Search)\n";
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
        bool hasS = false, hasG = false;
        for (int r = 0; r < N; r++) {
            for (int c = 0; c < N; c++) {
                char tok;
                cin >> tok;
                if (tok == 'S' || tok == 's') { sr = r; sc = c; grid[r][c] = 0; hasS = true; }
                else if (tok == 'G' || tok == 'g') { gr = r; gc = c; grid[r][c] = 0; hasG = true; }
                else if (tok == '1') grid[r][c] = 1;
                else grid[r][c] = 0;
            }
        }
        if (!hasS || !hasG) {
            cout << "Warning: S or G missing; defaulting S=(0,0), G=(5,5).\n";
        }
    }

    const int INF = 1000000;
    int gScore[N][N];
    pair<int, int> parent[N][N];
    bool closed[N][N];
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            gScore[r][c] = INF;
            parent[r][c] = {-1, -1};
            closed[r][c] = false;
        }
    }

    auto manhattan = [&](int r, int c) { return abs(r - gr) + abs(c - gc); };

    vector<CellNode> openList;
    vector<pair<int, int>> closedList;
    gScore[sr][sc] = 0;
    int h0 = manhattan(sr, sc);
    openList.push_back({sr, sc, 0, h0, h0});

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    int iter = 0;
    bool found = false;

    cout << "\n--- A* Search Trace ---\n";
    while (!openList.empty()) {
        iter++;
        int bestIdx = 0;
        for (size_t i = 1; i < openList.size(); i++) {
            if (openList[i].f < openList[bestIdx].f) bestIdx = (int)i;
        }
        CellNode cur = openList[bestIdx];
        openList.erase(openList.begin() + bestIdx);

        if (!closed[cur.r][cur.c]) {
            closed[cur.r][cur.c] = true;
            closedList.push_back({cur.r, cur.c});

            if (cur.r == gr && cur.c == gc) {
                found = true;
            } else {
                for (int d = 0; d < 4; d++) {
                    int nr = cur.r + dr[d], nc = cur.c + dc[d];
                    if (nr < 0 || nr >= N || nc < 0 || nc >= N) continue;
                    if (grid[nr][nc] == 1 || closed[nr][nc]) continue;

                    int tg = gScore[cur.r][cur.c] + 1;
                    if (tg < gScore[nr][nc]) {
                        gScore[nr][nc] = tg;
                        parent[nr][nc] = {cur.r, cur.c};
                        int h = manhattan(nr, nc);
                        int f = tg + h;
                        bool updated = false;
                        for (size_t j = 0; j < openList.size(); j++) {
                            if (openList[j].r == nr && openList[j].c == nc) {
                                openList[j] = {nr, nc, tg, h, f};
                                updated = true;
                                break;
                            }
                        }
                        if (!updated) openList.push_back({nr, nc, tg, h, f});
                    }
                }
            }
        }

        cout << "Iter " << iter << " | Open: ";
        if (openList.empty()) cout << "[Empty]";
        for (size_t i = 0; i < openList.size(); i++) {
            cout << "(" << openList[i].r << "," << openList[i].c << ",f=" << openList[i].f << ") ";
        }
        cout << "\n         Closed: ";
        for (size_t i = 0; i < closedList.size(); i++) {
            cout << "(" << closedList[i].first << "," << closedList[i].second << ") ";
        }
        cout << "\n";

        if (found) break;
    }

    if (!found) {
        cout << "\nNo collision-free path exists from S to G.\n";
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

    cout << "\n=== Warehouse 6x6 Grid with Optimal A* Path (*) ===\n";
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) cout << disp[r][c] << " ";
        cout << "\n";
    }
    cout << "Path: ";
    for (size_t i = 0; i < path.size(); i++) {
        cout << "(" << path[i].first << "," << path[i].second << ")";
        if (i + 1 < path.size()) cout << " -> ";
    }
    cout << "\nOptimal Path Cost: " << gScore[gr][gc] << " steps\n";

    return 0;
}
