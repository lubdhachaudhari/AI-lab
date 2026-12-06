/*
 * Problem 54: Water Distribution Pipeline Network Optimization using ACO
 * Description:
 *   Connects a Central Reservoir (node 0) to 6 residential areas (nodes 1..6)
 *   with minimum total pipeline installation cost (Spanning Tree Optimization).
 *   Ants grow connected networks from the reservoir using pheromone and cost
 *   heuristics, updating pheromones based on total installation cost.
 */

#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int N_PTS = 7;

double rand01() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q54: Water Pipeline Network Design (ACO)\n";
    cout << "====================================================\n";
    cout << "Enter ACO iterations (e.g., 40, or 1 for default 40): ";

    int maxIter;
    while (!(cin >> maxIter) || maxIter < 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input: ";
    }
    if (maxIter == 1) maxIter = 40;

    string names[N_PTS] = {
        "Reservoir", "Zone_A", "Zone_B", "Zone_C", "Zone_D", "Zone_E", "Zone_F"
    };

    double pipeCost[N_PTS][N_PTS] = {0};
    auto addPipe = [&](int u, int v, double c) { pipeCost[u][v] = pipeCost[v][u] = c; };
    addPipe(0, 1, 12); addPipe(0, 2, 18); addPipe(0, 3, 25);
    addPipe(1, 2, 10); addPipe(1, 4, 22);
    addPipe(2, 3, 14); addPipe(2, 4, 16); addPipe(2, 5, 20);
    addPipe(3, 5, 11); addPipe(3, 6, 24);
    addPipe(4, 5, 15); addPipe(4, 6, 17);
    addPipe(5, 6, 13);

    double tau[N_PTS][N_PTS];
    for (int i = 0; i < N_PTS; i++)
        for (int j = 0; j < N_PTS; j++)
            tau[i][j] = (pipeCost[i][j] > 0) ? 1.0 : 0.0;

    const int NUM_ANTS = 16;
    vector<pair<int, int>> bestEdges;
    double bestTotalCost = 1e18;

    cout << "\n--- ACO Spanning Network Optimization ---\n";
    for (int it = 1; it <= maxIter; it++) {
        vector<vector<pair<int, int>>> antTrees(NUM_ANTS);
        vector<double> antCosts(NUM_ANTS, 0.0);

        for (int k = 0; k < NUM_ANTS; k++) {
            vector<bool> inTree(N_PTS, false);
            inTree[0] = true;
            int countIn = 1;

            while (countIn < N_PTS) {
                vector<pair<int, int>> candEdges;
                vector<double> probs;
                double sumP = 0.0;

                for (int u = 0; u < N_PTS; u++) {
                    if (!inTree[u]) continue;
                    for (int v = 0; v < N_PTS; v++) {
                        if (!inTree[v] && pipeCost[u][v] > 0) {
                            double p = tau[u][v] * pow(1.0 / pipeCost[u][v], 2.5);
                            candEdges.push_back({u, v});
                            probs.push_back(p);
                            sumP += p;
                        }
                    }
                }
                double r = rand01() * sumP, cum = 0.0;
                int pick = 0;
                for (size_t e = 0; e < candEdges.size(); e++) {
                    cum += probs[e];
                    pick = (int)e;
                    if (cum >= r) break;
                }
                int u = candEdges[pick].first, v = candEdges[pick].second;
                inTree[v] = true;
                countIn++;
                antTrees[k].push_back({u, v});
                antCosts[k] += pipeCost[u][v];
            }

            if (antCosts[k] < bestTotalCost) {
                bestTotalCost = antCosts[k];
                bestEdges = antTrees[k];
            }
        }

        for (int i = 0; i < N_PTS; i++)
            for (int j = 0; j < N_PTS; j++)
                if (pipeCost[i][j] > 0) tau[i][j] = max(0.05, 0.6 * tau[i][j]);

        for (int k = 0; k < NUM_ANTS; k++) {
            double dep = 100.0 / antCosts[k];
            for (size_t e = 0; e < antTrees[k].size(); e++) {
                int u = antTrees[k][e].first, v = antTrees[k][e].second;
                tau[u][v] += dep;
                tau[v][u] += dep;
            }
        }

        if (it == 1 || it % 10 == 0 || it == maxIter) {
            cout << "Iter " << setw(2) << it << " | Best Installation Cost: $"
                 << fixed << setprecision(2) << bestTotalCost << "k\n";
        }
    }

    cout << "\n=== Low-Cost Water Pipeline Network (ACO) ===\n";
    for (size_t e = 0; e < bestEdges.size(); e++) {
        int u = bestEdges[e].first, v = bestEdges[e].second;
        cout << "  " << names[u] << " -- " << names[v] << " (Cost = $" << pipeCost[u][v] << "k)\n";
    }
    cout << "Total Network Installation Cost: $" << fixed << setprecision(2) << bestTotalCost << "k\n";

    return 0;
}
