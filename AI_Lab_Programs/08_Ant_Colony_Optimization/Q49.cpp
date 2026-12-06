/*
 * Problem 49: Communication Network Routing using ACO
 * Description:
 *   10 routers connected via communication links with transmission cost & delay.
 *   Ants construct valid paths from Source Router to Destination Router using
 *   pheromone levels and link heuristic (1 / weighted cost), updating pheromones
 *   on successful paths.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int N_R = 10;

double rand01() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q49: Network Routing Optimization (ACO)\n";
    cout << "====================================================\n";

    double linkWeight[N_R][N_R] = {0};
    int linkCost[N_R][N_R] = {0}, linkDelay[N_R][N_R] = {0};
    auto addLink = [&](int u, int v, int c, int d) {
        linkCost[u][v] = linkCost[v][u] = c;
        linkDelay[u][v] = linkDelay[v][u] = d;
        linkWeight[u][v] = linkWeight[v][u] = c + 0.5 * d;
    };
    addLink(0, 1, 4, 5);  addLink(0, 2, 3, 8);  addLink(0, 3, 7, 4);
    addLink(1, 4, 5, 6);  addLink(1, 5, 8, 5);
    addLink(2, 4, 6, 4);  addLink(2, 6, 4, 7);
    addLink(3, 6, 3, 5);  addLink(3, 7, 6, 6);
    addLink(4, 8, 5, 4);  addLink(5, 8, 2, 6);  addLink(5, 9, 7, 5);
    addLink(6, 7, 2, 3);  addLink(6, 8, 6, 4);
    addLink(7, 9, 5, 4);  addLink(8, 9, 3, 3);

    int src = 0, dst = 9;
    cout << "1. Use default Source=R0, Destination=R9\n";
    cout << "2. Enter custom Source and Destination (0-9)\n";
    cout << "Enter choice (1 or 2): ";
    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }
    if (choice == 2) {
        cout << "Enter Source (0-9) and Destination (0-9): ";
        while (!(cin >> src >> dst) || src < 0 || src >= N_R || dst < 0 || dst >= N_R || src == dst) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input: ";
        }
    }

    double tau[N_R][N_R];
    for (int i = 0; i < N_R; i++)
        for (int j = 0; j < N_R; j++)
            tau[i][j] = (linkWeight[i][j] > 0) ? 1.0 : 0.0;

    const int MAX_ITER = 40, NUM_ANTS = 16;
    vector<int> bestPath;
    double bestWeight = 1e18;
    int bestCost = 0, bestDelay = 0;

    cout << "\n--- ACO Pheromone Updates ---\n";
    for (int it = 1; it <= MAX_ITER; it++) {
        vector<vector<int>> paths;
        vector<double> pWeights;

        for (int k = 0; k < NUM_ANTS; k++) {
            vector<bool> vis(N_R, false);
            vector<int> path = {src};
            vis[src] = true;
            int curr = src, cSum = 0, dSum = 0;
            double wSum = 0.0;

            while (curr != dst) {
                double probs[N_R] = {0}, sumP = 0.0;
                for (int nxt = 0; nxt < N_R; nxt++) {
                    if (linkWeight[curr][nxt] > 0 && !vis[nxt]) {
                        probs[nxt] = tau[curr][nxt] * pow(1.0 / linkWeight[curr][nxt], 2.0);
                        sumP += probs[nxt];
                    }
                }
                if (sumP <= 0.0) break;
                double r = rand01() * sumP, cum = 0.0;
                int chosen = -1;
                for (int nxt = 0; nxt < N_R; nxt++) {
                    if (probs[nxt] > 0) {
                        cum += probs[nxt];
                        chosen = nxt;
                        if (cum >= r) break;
                    }
                }
                wSum += linkWeight[curr][chosen];
                cSum += linkCost[curr][chosen];
                dSum += linkDelay[curr][chosen];
                curr = chosen;
                vis[curr] = true;
                path.push_back(curr);
            }

            if (curr == dst) {
                paths.push_back(path);
                pWeights.push_back(wSum);
                if (wSum < bestWeight) {
                    bestWeight = wSum; bestPath = path; bestCost = cSum; bestDelay = dSum;
                }
            }
        }

        for (int i = 0; i < N_R; i++)
            for (int j = 0; j < N_R; j++)
                if (linkWeight[i][j] > 0) tau[i][j] = max(0.05, 0.6 * tau[i][j]);

        for (size_t p = 0; p < paths.size(); p++) {
            double dep = 30.0 / pWeights[p];
            for (size_t s = 0; s + 1 < paths[p].size(); s++) {
                int u = paths[p][s], v = paths[p][s + 1];
                tau[u][v] += dep;
                tau[v][u] += dep;
            }
        }

        if (it == 1 || it % 10 == 0 || it == MAX_ITER) {
            cout << "Iter " << setw(2) << it << " | Best Weighted Cost: " << fixed << setprecision(2)
                 << bestWeight << " | Pheromone(first hop): " << setprecision(3)
                 << (bestPath.size() >= 2 ? tau[bestPath[0]][bestPath[1]] : 0.0) << "\n";
        }
    }

    cout << "\n=== Optimized Network Path (ACO) ===\n";
    cout << "Route: ";
    for (size_t i = 0; i < bestPath.size(); i++) {
        cout << "R" << bestPath[i] << (i + 1 < bestPath.size() ? " -> " : "");
    }
    cout << "\nTransmission Cost : " << bestCost << "\n";
    cout << "Total Delay       : " << bestDelay << " ms\n";
    cout << "Combined Cost     : " << fixed << setprecision(2) << bestWeight << "\n";

    return 0;
}
