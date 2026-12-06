/*
 * Problem 52: Autonomous Warehouse Robot Pathfinding using ACO
 * Description:
 *   2D warehouse grid with free cells (0) and obstacle cells (1).
 *   Ants move from Start (0,0) to Goal (R-1,C-1) using cell pheromone levels
 *   and Euclidean distance heuristic to destination.
 *   Updates pheromones, finds the shortest collision-free path, and prints the grid.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int ROWS = 6, COLS = 6;

double rand01() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q52: Warehouse Robot Grid Pathfinding (ACO)\n";
    cout << "====================================================\n";
    cout << "Enter ACO iterations (e.g., 40, or 1 for default 40): ";

    int maxIter;
    while (!(cin >> maxIter) || maxIter < 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input: ";
    }
    if (maxIter == 1) maxIter = 40;

    int grid[ROWS][COLS] = {
        {0, 0, 0, 1, 0, 0},
        {1, 1, 0, 1, 0, 1},
        {0, 0, 0, 0, 0, 0},
        {0, 1, 1, 1, 0, 0},
        {0, 0, 0, 1, 0, 1},
        {0, 1, 0, 0, 0, 0}
    };

    int sr = 0, sc = 0, gr = 5, gc = 5;
    double tau[ROWS][COLS];
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            tau[r][c] = (grid[r][c] == 0) ? 1.0 : 0.0;

    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    vector<pair<int, int>> bestPath;
    int bestLen = 100000;
    const int NUM_ANTS = 30;

    cout << "\n--- ACO Grid Exploration ---\n";
    for (int it = 1; it <= maxIter; it++) {
        vector<vector<pair<int, int>>> goodPaths;

        for (int k = 0; k < NUM_ANTS; k++) {
            vector<vector<bool>> vis(ROWS, vector<bool>(COLS, false));
            vector<pair<int, int>> path;
            int r = sr, c = sc;
            vis[r][c] = true;
            path.push_back({r, c});

            int steps = 0;
            while (!(r == gr && c == gc) && steps < 40) {
                steps++;
                double probs[4] = {0}, sumP = 0.0;
                for (int d = 0; d < 4; d++) {
                    int nr = r + dr[d], nc = c + dc[d];
                    if (nr >= 0 && nr < ROWS && nc >= 0 && nc < COLS && grid[nr][nc] == 0 && !vis[nr][nc]) {
                        double distGoal = sqrt(pow(gr - nr, 2) + pow(gc - nc, 2));
                        double eta = 1.0 / (distGoal + 0.5);
                        probs[d] = tau[nr][nc] * pow(eta, 2.5);
                        sumP += probs[d];
                    }
                }
                if (sumP <= 0.0) break;
                double rv = rand01() * sumP, cum = 0.0;
                int chosenDir = -1;
                for (int d = 0; d < 4; d++) {
                    if (probs[d] > 0) {
                        cum += probs[d];
                        chosenDir = d;
                        if (cum >= rv) break;
                    }
                }
                r += dr[chosenDir];
                c += dc[chosenDir];
                vis[r][c] = true;
                path.push_back({r, c});
            }

            if (r == gr && c == gc) {
                goodPaths.push_back(path);
                if ((int)path.size() - 1 < bestLen) {
                    bestLen = (int)path.size() - 1;
                    bestPath = path;
                }
            }
        }

        for (int r = 0; r < ROWS; r++)
            for (int c = 0; c < COLS; c++)
                if (grid[r][c] == 0) tau[r][c] = max(0.05, 0.65 * tau[r][c]);

        for (size_t p = 0; p < goodPaths.size(); p++) {
            double dep = 20.0 / (goodPaths[p].size() - 1);
            for (size_t s = 0; s < goodPaths[p].size(); s++) {
                tau[goodPaths[p][s].first][goodPaths[p][s].second] += dep;
            }
        }

        if (it == 1 || it % 10 == 0 || it == maxIter) {
            cout << "Iter " << setw(2) << it << " | Best Path Steps: " << bestLen
                 << " | Center Cell Pheromone(2,2)=" << fixed << setprecision(3) << tau[2][2] << "\n";
        }
    }

    char disp[ROWS][COLS];
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLS; c++)
            disp[r][c] = (grid[r][c] == 1) ? '#' : '.';

    for (size_t i = 0; i < bestPath.size(); i++) {
        disp[bestPath[i].first][bestPath[i].second] = '*';
    }
    disp[sr][sc] = 'S';
    disp[gr][gc] = 'G';

    cout << "\n=== Warehouse Grid with Optimal ACO Path (*) ===\n";
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) cout << disp[r][c] << " ";
        cout << "\n";
    }
    cout << "Path Coordinates: ";
    for (size_t i = 0; i < bestPath.size(); i++) {
        cout << "(" << bestPath[i].first << "," << bestPath[i].second << ")";
        if (i + 1 < bestPath.size()) cout << " -> ";
    }
    cout << "\nShortest Path Steps: " << bestLen << "\n";

    return 0;
}
