/*
 * Problem 53: Electric Vehicle Route Planning with Charging Stations using ACO
 * Description:
 *   An EV travels from Start (node 0) to Destination (node 7) through a city
 *   network containing regular intersections and Charging Stations.
 *   Ants track remaining battery capacity along edges; reaching a charging
 *   station recharges the battery to full capacity.
 *   Finds the minimum-distance feasible route.
 */

#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int N_LOC = 8;

double rand01() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q53: EV Route Planning with Charging (ACO)\n";
    cout << "====================================================\n";
    cout << "Enter EV battery capacity in kWh (recommended 25-40, or 1 for default 30 kWh): ";

    double maxBatt;
    while (!(cin >> maxBatt) || maxBatt <= 0) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input: ";
    }
    if (fabs(maxBatt - 1.0) < 1e-6) maxBatt = 30.0;

    string names[N_LOC] = {
        "Start_Depot", "Node_1", "CS_North(Chg)", "Node_3",
        "CS_Central(Chg)", "Node_5", "CS_East(Chg)", "Destination"
    };
    bool isCharger[N_LOC] = {false, false, true, false, true, false, true, false};

    double dist[N_LOC][N_LOC] = {0};
    double energy[N_LOC][N_LOC] = {0};
    auto addRoad = [&](int u, int v, double d) {
        dist[u][v] = dist[v][u] = d;
        energy[u][v] = energy[v][u] = d * 1.0; // 1 kWh per km
    };
    addRoad(0, 1, 14); addRoad(0, 2, 18);
    addRoad(1, 3, 15); addRoad(1, 4, 12);
    addRoad(2, 4, 14); addRoad(2, 5, 20);
    addRoad(3, 7, 18); addRoad(4, 5, 11);
    addRoad(4, 6, 13); addRoad(5, 7, 16);
    addRoad(6, 7, 12);

    double tau[N_LOC][N_LOC];
    for (int i = 0; i < N_LOC; i++)
        for (int j = 0; j < N_LOC; j++)
            tau[i][j] = (dist[i][j] > 0) ? 1.0 : 0.0;

    const int MAX_ITER = 40, NUM_ANTS = 20;
    vector<int> bestRoute;
    double bestDist = 1e18;

    cout << "\n--- ACO EV Route Search (Battery = " << maxBatt << " kWh) ---\n";
    for (int it = 1; it <= MAX_ITER; it++) {
        vector<vector<int>> feasibleRoutes;
        vector<double> routeDists;

        for (int k = 0; k < NUM_ANTS; k++) {
            vector<bool> vis(N_LOC, false);
            vector<int> path = {0};
            vis[0] = true;
            int curr = 0;
            double batt = maxBatt, totDist = 0.0;

            while (curr != 7) {
                double probs[N_LOC] = {0}, sumP = 0.0;
                for (int nxt = 0; nxt < N_LOC; nxt++) {
                    if (dist[curr][nxt] > 0 && !vis[nxt] && energy[curr][nxt] <= batt) {
                        double eta = 1.0 / dist[curr][nxt];
                        if (isCharger[nxt] && batt < maxBatt * 0.6) eta *= 1.5;
                        probs[nxt] = tau[curr][nxt] * pow(eta, 2.0);
                        sumP += probs[nxt];
                    }
                }
                if (sumP <= 0.0) break;
                double r = rand01() * sumP, cum = 0.0;
                int chosen = -1;
                for (int nxt = 0; nxt < N_LOC; nxt++) {
                    if (probs[nxt] > 0) {
                        cum += probs[nxt];
                        chosen = nxt;
                        if (cum >= r) break;
                    }
                }
                totDist += dist[curr][chosen];
                batt -= energy[curr][chosen];
                curr = chosen;
                vis[curr] = true;
                path.push_back(curr);
                if (isCharger[curr]) batt = maxBatt; // Recharge to 100%
            }

            if (curr == 7) {
                feasibleRoutes.push_back(path);
                routeDists.push_back(totDist);
                if (totDist < bestDist) { bestDist = totDist; bestRoute = path; }
            }
        }

        for (int i = 0; i < N_LOC; i++)
            for (int j = 0; j < N_LOC; j++)
                if (dist[i][j] > 0) tau[i][j] = max(0.05, 0.6 * tau[i][j]);

        for (size_t p = 0; p < feasibleRoutes.size(); p++) {
            double dep = 50.0 / routeDists[p];
            for (size_t s = 0; s + 1 < feasibleRoutes[p].size(); s++) {
                int u = feasibleRoutes[p][s], v = feasibleRoutes[p][s + 1];
                tau[u][v] += dep;
                tau[v][u] += dep;
            }
        }

        if (it == 1 || it % 10 == 0 || it == MAX_ITER) {
            cout << "Iter " << setw(2) << it << " | Best Feasible Distance: "
                 << (bestRoute.empty() ? -1.0 : bestDist) << " km\n";
        }
    }

    if (bestRoute.empty()) {
        cout << "\nNo feasible EV route found for battery capacity " << maxBatt << " kWh.\n";
    } else {
        cout << "\n=== Optimized EV Route with Charging Stations ===\n";
        for (size_t i = 0; i < bestRoute.size(); i++) {
            cout << names[bestRoute[i]];
            if (i + 1 < bestRoute.size()) cout << " -> ";
        }
        cout << "\nTotal Distance: " << fixed << setprecision(2) << bestDist << " km\n";
    }

    return 0;
}
