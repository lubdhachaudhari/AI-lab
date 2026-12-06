/*
 * Problem 48: Ambulance Shortest-Time Route Optimization using ACO
 * Description:
 *   Finds the minimum-time path from a Hospital (node 0) to an Emergency Site
 *   across city intersections connected by weighted roads (travel times).
 *   Uses ACO transition probabilities, pheromone evaporation and updating.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int N_INT = 8;

double rand01() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q48: Ambulance Shortest-Time Path (ACO)\n";
    cout << "====================================================\n";

    string names[N_INT] = {
        "Hospital", "Signal_A", "Circle_B", "Bridge_C",
        "Market_D", "Park_E", "Flyover_F", "Emergency_Site"
    };

    double travelTime[N_INT][N_INT] = {0};
    auto addRoad = [&](int u, int v, double t) { travelTime[u][v] = travelTime[v][u] = t; };
    addRoad(0, 1, 4.0); addRoad(0, 2, 6.0);
    addRoad(1, 3, 5.0); addRoad(1, 4, 7.0);
    addRoad(2, 4, 3.5); addRoad(2, 5, 6.5);
    addRoad(3, 6, 4.5); addRoad(4, 6, 5.5);
    addRoad(4, 7, 8.0); addRoad(5, 7, 4.0);
    addRoad(6, 7, 3.0);

    int src = 0, dst = 7;
    cout << "Enter ACO iterations (e.g., 40, or 1 for default 40): ";
    int maxIter;
    while (!(cin >> maxIter) || maxIter < 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input: ";
    }
    if (maxIter == 1) maxIter = 40;

    double tau[N_INT][N_INT];
    for (int i = 0; i < N_INT; i++)
        for (int j = 0; j < N_INT; j++)
            tau[i][j] = (travelTime[i][j] > 0) ? 1.0 : 0.0;

    const int NUM_ANTS = 15;
    const double alpha = 1.0, beta = 2.0, rho = 0.4, Q = 20.0;

    vector<int> bestPath;
    double bestTime = 1e18;

    cout << "\n--- ACO Pheromone & Route Updates ---\n";
    for (int it = 1; it <= maxIter; it++) {
        vector<vector<int>> paths;
        vector<double> times;

        for (int k = 0; k < NUM_ANTS; k++) {
            vector<bool> vis(N_INT, false);
            vector<int> path = {src};
            vis[src] = true;
            int curr = src;
            double totalT = 0.0;

            while (curr != dst) {
                double probs[N_INT] = {0}, sumP = 0.0;
                for (int nxt = 0; nxt < N_INT; nxt++) {
                    if (travelTime[curr][nxt] > 0 && !vis[nxt]) {
                        probs[nxt] = pow(tau[curr][nxt], alpha) * pow(1.0 / travelTime[curr][nxt], beta);
                        sumP += probs[nxt];
                    }
                }
                if (sumP <= 0.0) break;
                double r = rand01() * sumP, cum = 0.0;
                int chosen = -1;
                for (int nxt = 0; nxt < N_INT; nxt++) {
                    if (probs[nxt] > 0) {
                        cum += probs[nxt];
                        if (cum >= r) { chosen = nxt; break; }
                        chosen = nxt;
                    }
                }
                totalT += travelTime[curr][chosen];
                curr = chosen;
                vis[curr] = true;
                path.push_back(curr);
            }
            if (curr == dst) {
                paths.push_back(path);
                times.push_back(totalT);
                if (totalT < bestTime) { bestTime = totalT; bestPath = path; }
            }
        }

        for (int i = 0; i < N_INT; i++)
            for (int j = 0; j < N_INT; j++)
                if (travelTime[i][j] > 0) tau[i][j] = max(0.05, (1.0 - rho) * tau[i][j]);

        for (size_t p = 0; p < paths.size(); p++) {
            double dep = Q / times[p];
            for (size_t s = 0; s + 1 < paths[p].size(); s++) {
                int u = paths[p][s], v = paths[p][s + 1];
                tau[u][v] += dep;
                tau[v][u] += dep;
            }
        }

        if (it == 1 || it % 10 == 0 || it == maxIter) {
            cout << "Iter " << setw(2) << it << " | Best Time: " << fixed << setprecision(2) << bestTime
                 << " min | Pheromone on first hop: " << setprecision(3)
                 << (bestPath.size() >= 2 ? tau[bestPath[0]][bestPath[1]] : 0.0) << "\n";
        }
    }

    cout << "\n=== Optimized Ambulance Route (ACO) ===\n";
    for (size_t i = 0; i < bestPath.size(); i++) {
        cout << names[bestPath[i]] << (i + 1 < bestPath.size() ? " -> " : "");
    }
    cout << "\nMinimum Estimated Travel Time: " << fixed << setprecision(2) << bestTime << " minutes\n";

    return 0;
}
