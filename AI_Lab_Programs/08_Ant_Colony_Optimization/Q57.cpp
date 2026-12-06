/*
 * Problem 57: Telecom Communication Tower Placement using ACO
 * Description:
 *   8 candidate tower locations in a city, each with a coverage radius and
 *   installation cost. Ants select a subset of tower locations to maximize
 *   geographical coverage at minimum installation cost.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int N_SITES = 8;
const int GRID = 20;

struct TowerSite {
    double x, y, radius, cost;
};

double rand01() { return (double)rand() / RAND_MAX; }

double evalTowers(const vector<int>& sel, const TowerSite sites[N_SITES], double& covPct, double& totCost) {
    totCost = 0.0;
    for (int s = 0; s < N_SITES; s++) if (sel[s]) totCost += sites[s].cost;
    int cov = 0;
    for (int gx = 0; gx < GRID; gx++) {
        for (int gy = 0; gy < GRID; gy++) {
            for (int s = 0; s < N_SITES; s++) {
                if (sel[s] && sqrt(pow(gx + 0.5 - sites[s].x, 2) + pow(gy + 0.5 - sites[s].y, 2)) <= sites[s].radius) {
                    cov++;
                    break;
                }
            }
        }
    }
    covPct = (100.0 * cov) / (GRID * GRID);
    return covPct - 0.12 * totCost;
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q57: Telecom Tower Placement (ACO)\n";
    cout << "====================================================\n";
    cout << "Enter ACO iterations (e.g., 40, or 1 for default 40): ";

    int maxIter;
    while (!(cin >> maxIter) || maxIter < 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input: ";
    }
    if (maxIter == 1) maxIter = 40;

    TowerSite sites[N_SITES] = {
        {4, 4, 7.0, 50},   {15, 5, 7.0, 55},  {5, 15, 7.0, 52},  {15, 15, 7.0, 58},
        {10, 10, 8.0, 75}, {10, 3, 6.0, 40},  {3, 10, 6.0, 42},  {17, 10, 6.0, 45}
    };

    vector<double> tau(N_SITES, 1.0);
    const int NUM_ANTS = 20;
    vector<int> bestSel(N_SITES, 0);
    double bestFit = -1e9, bestCov = 0, bestCost = 0;

    cout << "\n--- ACO Tower Site Selection ---\n";
    for (int it = 1; it <= maxIter; it++) {
        vector<vector<int>> antSels(NUM_ANTS, vector<int>(N_SITES, 0));
        vector<double> antFits(NUM_ANTS);

        for (int k = 0; k < NUM_ANTS; k++) {
            int numPick = 2 + rand() % 4;
            vector<bool> used(N_SITES, false);
            for (int step = 0; step < numPick; step++) {
                double probs[N_SITES] = {0}, sumP = 0.0;
                for (int s = 0; s < N_SITES; s++) {
                    if (!used[s]) {
                        double eta = (sites[s].radius * sites[s].radius) / sites[s].cost;
                        probs[s] = tau[s] * eta;
                        sumP += probs[s];
                    }
                }
                double r = rand01() * sumP, cum = 0.0;
                int pick = 0;
                for (int s = 0; s < N_SITES; s++) {
                    if (!used[s]) { cum += probs[s]; pick = s; if (cum >= r) break; }
                }
                used[pick] = true;
                antSels[k][pick] = 1;
            }
            double cov = 0, cost = 0;
            antFits[k] = evalTowers(antSels[k], sites, cov, cost);
            if (antFits[k] > bestFit) {
                bestFit = antFits[k]; bestSel = antSels[k]; bestCov = cov; bestCost = cost;
            }
        }

        for (int s = 0; s < N_SITES; s++) tau[s] = max(0.05, 0.65 * tau[s]);
        for (int k = 0; k < NUM_ANTS; k++) {
            double dep = max(0.1, antFits[k] / 20.0);
            for (int s = 0; s < N_SITES; s++) if (antSels[k][s]) tau[s] += dep;
        }

        if (it == 1 || it % 10 == 0 || it == maxIter) {
            cout << "Iter " << setw(2) << it << " | Coverage: " << fixed << setprecision(2) << bestCov
                 << "% | Cost: $" << bestCost << "k | Fitness: " << bestFit << "\n";
        }
    }

    cout << "\n=== Optimized Telecom Tower Locations (ACO) ===\n";
    for (int s = 0; s < N_SITES; s++) {
        if (bestSel[s]) {
            cout << "  Site S" << (s + 1) << " at (" << sites[s].x << ", " << sites[s].y
                 << ") | Radius=" << sites[s].radius << " | Cost=$" << sites[s].cost << "k\n";
        }
    }
    cout << "Geographical Coverage : " << fixed << setprecision(2) << bestCov << "%\n";
    cout << "Total Installation Cost: $" << bestCost << "k\n";

    return 0;
}
