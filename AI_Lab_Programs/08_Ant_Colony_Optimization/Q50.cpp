/*
 * Problem 50: Tourist Route Recommendation using ACO
 * Description:
 *   8 tourist attractions starting and ending at a Hotel (9 nodes total).
 *   Uses ACO with distance matrix, pheromone evaporation & deposition to find
 *   the shortest visiting itinerary.
 */

#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int N_PLACES = 9; // 0 = Hotel, 1..8 = Tourist Attractions

double rand01() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q50: Tourist Route Recommendation (ACO)\n";
    cout << "====================================================\n";
    cout << "Enter ACO iterations (e.g., 50, or 1 for default 50): ";

    int maxIter;
    while (!(cin >> maxIter) || maxIter < 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input: ";
    }
    if (maxIter == 1) maxIter = 50;

    string names[N_PLACES] = {
        "Hotel", "Museum", "Old_Fort", "Botanical_Park", "Lakefront",
        "Art_Gallery", "Science_Center", "City_Market", "Hill_Temple"
    };
    double coords[N_PLACES][2] = {
        {10, 10}, {25, 15}, {40, 20}, {55, 12}, {65, 35},
        {50, 55}, {30, 60}, {15, 45}, {20, 28}
    };

    double dist[N_PLACES][N_PLACES], tau[N_PLACES][N_PLACES];
    for (int i = 0; i < N_PLACES; i++) {
        for (int j = 0; j < N_PLACES; j++) {
            dist[i][j] = sqrt(pow(coords[i][0] - coords[j][0], 2) + pow(coords[i][1] - coords[j][1], 2));
            tau[i][j] = 1.0;
        }
    }

    const int NUM_ANTS = 18;
    vector<int> bestTour;
    double bestDist = 1e18;

    cout << "\n--- ACO Itinerary Search ---\n";
    for (int it = 1; it <= maxIter; it++) {
        vector<vector<int>> tours(NUM_ANTS);
        vector<double> dList(NUM_ANTS, 0.0);

        for (int k = 0; k < NUM_ANTS; k++) {
            vector<bool> vis(N_PLACES, false);
            int curr = 0;
            vis[0] = true;
            tours[k].push_back(0);

            for (int step = 1; step < N_PLACES; step++) {
                double probs[N_PLACES] = {0}, sumP = 0.0;
                for (int nxt = 0; nxt < N_PLACES; nxt++) {
                    if (!vis[nxt]) {
                        probs[nxt] = tau[curr][nxt] * pow(1.0 / max(dist[curr][nxt], 1e-6), 2.5);
                        sumP += probs[nxt];
                    }
                }
                double r = rand01() * sumP, cum = 0.0;
                int chosen = -1;
                for (int nxt = 0; nxt < N_PLACES; nxt++) {
                    if (!vis[nxt]) {
                        cum += probs[nxt];
                        chosen = nxt;
                        if (cum >= r) break;
                    }
                }
                dList[k] += dist[curr][chosen];
                curr = chosen;
                vis[curr] = true;
                tours[k].push_back(curr);
            }
            dList[k] += dist[curr][0];
            tours[k].push_back(0);
            if (dList[k] < bestDist) { bestDist = dList[k]; bestTour = tours[k]; }
        }

        for (int i = 0; i < N_PLACES; i++)
            for (int j = 0; j < N_PLACES; j++)
                tau[i][j] = max(0.02, 0.55 * tau[i][j]);

        for (int k = 0; k < NUM_ANTS; k++) {
            double dep = 80.0 / dList[k];
            for (size_t s = 0; s + 1 < tours[k].size(); s++) {
                int u = tours[k][s], v = tours[k][s + 1];
                tau[u][v] += dep;
                tau[v][u] += dep;
            }
        }

        if (it == 1 || it % 10 == 0 || it == maxIter) {
            cout << "Iter " << setw(2) << it << " | Best Distance: " << fixed << setprecision(2)
                 << bestDist << " km | Pheromone(Hotel->" << names[bestTour[1]] << ")="
                 << setprecision(3) << tau[0][bestTour[1]] << "\n";
        }
    }

    cout << "\n=== Optimized Tourist Itinerary (ACO) ===\n";
    for (size_t i = 0; i < bestTour.size(); i++) {
        cout << names[bestTour[i]] << (i + 1 < bestTour.size() ? " -> " : "");
    }
    cout << "\nTotal Travelling Distance: " << fixed << setprecision(2) << bestDist << " km\n";

    return 0;
}
