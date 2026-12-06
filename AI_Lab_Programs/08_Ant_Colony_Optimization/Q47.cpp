/*
 * Problem 47: Logistics Delivery Route Optimization using ACO (TSP)
 * Description:
 *   Central warehouse (node 0) and 10 customer locations (1..10).
 *   Ants construct complete delivery tours using transition probabilities
 *   P(i->j) proportional to tau[i][j]^alpha * (1/dist[i][j])^beta.
 *   Applies pheromone evaporation and deposition, displays pheromone updates,
 *   distance improvement over iterations, and the optimal route.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int N_NODES = 11; // 0 = Warehouse, 1..10 = Customers

double rand01() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q47: Logistics Delivery Route (Ant Colony Opt.)\n";
    cout << "====================================================\n";
    cout << "Enter number of ACO iterations (e.g., 60, or 1 for default 60): ";

    int maxIter;
    while (!(cin >> maxIter) || maxIter < 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input: ";
    }
    if (maxIter == 1) maxIter = 60;

    double coords[N_NODES][2] = {
        {50, 50},
        {10, 20}, {20, 80}, {35, 15}, {40, 75}, {65, 85},
        {80, 70}, {90, 40}, {75, 15}, {55, 25}, {25, 45}
    };

    double dist[N_NODES][N_NODES];
    double tau[N_NODES][N_NODES];
    for (int i = 0; i < N_NODES; i++) {
        for (int j = 0; j < N_NODES; j++) {
            double dx = coords[i][0] - coords[j][0];
            double dy = coords[i][1] - coords[j][1];
            dist[i][j] = sqrt(dx * dx + dy * dy);
            tau[i][j] = 1.0;
        }
    }

    const int NUM_ANTS = 20;
    const double alpha = 1.0, beta = 3.0, rho = 0.5, Q = 100.0;

    vector<int> bestTour;
    double bestDist = 1e18;

    cout << "\n--- ACO Iterations & Pheromone Updates ---\n";
    for (int it = 1; it <= maxIter; it++) {
        vector<vector<int>> antTours(NUM_ANTS);
        vector<double> antDists(NUM_ANTS, 0.0);

        for (int k = 0; k < NUM_ANTS; k++) {
            vector<bool> vis(N_NODES, false);
            int curr = 0; // Start at warehouse
            vis[0] = true;
            antTours[k].push_back(0);

            for (int step = 1; step < N_NODES; step++) {
                double probs[N_NODES] = {0};
                double sumP = 0.0;
                for (int nxt = 0; nxt < N_NODES; nxt++) {
                    if (!vis[nxt]) {
                        double eta = 1.0 / max(dist[curr][nxt], 1e-6);
                        probs[nxt] = pow(tau[curr][nxt], alpha) * pow(eta, beta);
                        sumP += probs[nxt];
                    }
                }
                double r = rand01() * sumP;
                double cum = 0.0;
                int chosen = -1;
                for (int nxt = 0; nxt < N_NODES; nxt++) {
                    if (!vis[nxt]) {
                        cum += probs[nxt];
                        if (cum >= r || chosen == -1) {
                            chosen = nxt;
                            if (cum >= r) break;
                        }
                    }
                }
                antDists[k] += dist[curr][chosen];
                curr = chosen;
                vis[curr] = true;
                antTours[k].push_back(curr);
            }
            antDists[k] += dist[curr][0];
            antTours[k].push_back(0);

            if (antDists[k] < bestDist) {
                bestDist = antDists[k];
                bestTour = antTours[k];
            }
        }

        // Evaporation
        for (int i = 0; i < N_NODES; i++)
            for (int j = 0; j < N_NODES; j++)
                tau[i][j] = max(0.01, (1.0 - rho) * tau[i][j]);

        // Deposition
        for (int k = 0; k < NUM_ANTS; k++) {
            double dep = Q / antDists[k];
            for (size_t s = 0; s + 1 < antTours[k].size(); s++) {
                int u = antTours[k][s], v = antTours[k][s + 1];
                tau[u][v] += dep;
                tau[v][u] += dep;
            }
        }

        if (it == 1 || it % 10 == 0 || it == maxIter) {
            int bars = max(1, (int)(3000.0 / bestDist));
            cout << "Iter " << setw(2) << it << " | Best Dist: " << fixed << setprecision(2)
                 << setw(6) << bestDist << " | Sample Pheromone tau[0][" << bestTour[1] << "]="
                 << setprecision(3) << tau[0][bestTour[1]] << " | ";
            for (int b = 0; b < min(bars, 20); b++) cout << "#";
            cout << "\n";
        }
    }

    cout << "\n=== Optimal Delivery Route (ACO) ===\n";
    for (size_t i = 0; i < bestTour.size(); i++) {
        if (bestTour[i] == 0) cout << "Warehouse";
        else cout << "C" << bestTour[i];
        if (i + 1 < bestTour.size()) cout << " -> ";
    }
    cout << "\nMinimum Total Distance: " << fixed << setprecision(2) << bestDist << "\n";

    return 0;
}
