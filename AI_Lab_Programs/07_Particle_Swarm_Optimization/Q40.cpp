/*
 * Problem 40: Manufacturing Production Allocation using PSO
 * Description:
 *   Allocates multiple product batches across 3 machines with limited operating
 *   capacities. Minimizes combined total production cost and completion time.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int NUM_PROD = 8;
const int NUM_MACH = 3;

double rand01() { return (double)rand() / RAND_MAX; }

double evalProduction(const vector<double>& pos, const double procTime[NUM_PROD][NUM_MACH],
                      const double prodCost[NUM_PROD][NUM_MACH], const double machCap[NUM_MACH],
                      double& totalCost, double& makespan, int& capViol) {
    double machTime[NUM_MACH] = {0};
    totalCost = 0.0;
    for (int p = 0; p < NUM_PROD; p++) {
        int m = min(NUM_MACH - 1, max(0, (int)floor(pos[p])));
        machTime[m] += procTime[p][m];
        totalCost += prodCost[p][m];
    }

    makespan = 0.0;
    capViol = 0;
    double penalty = 0.0;
    for (int m = 0; m < NUM_MACH; m++) {
        if (machTime[m] > makespan) makespan = machTime[m];
        if (machTime[m] > machCap[m]) {
            capViol++;
            penalty += (machTime[m] - machCap[m]) * 100.0;
        }
    }
    return totalCost + makespan * 10.0 + penalty;
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q40: Manufacturing Production Allocation (PSO)\n";
    cout << "====================================================\n";
    cout << "Enter number of PSO iterations (e.g., 80, or 1 for default 80): ";

    int maxIter;
    while (!(cin >> maxIter) || maxIter < 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input: ";
    }
    if (maxIter == 1) maxIter = 80;

    double procTime[NUM_PROD][NUM_MACH] = {
        {4, 6, 5}, {5, 4, 7}, {6, 5, 4}, {3, 5, 6},
        {7, 4, 5}, {4, 6, 4}, {5, 5, 6}, {6, 4, 5}
    };
    double prodCost[NUM_PROD][NUM_MACH] = {
        {40, 55, 50}, {52, 42, 60}, {58, 48, 38}, {35, 45, 52},
        {65, 44, 48}, {42, 58, 40}, {48, 46, 54}, {56, 39, 49}
    };
    double machCap[NUM_MACH] = {16.0, 16.0, 16.0};

    const int SWARM = 30;
    vector<vector<double>> pos(SWARM, vector<double>(NUM_PROD));
    vector<vector<double>> vel(SWARM, vector<double>(NUM_PROD));
    vector<vector<double>> pBest(SWARM, vector<double>(NUM_PROD));
    vector<double> pBestFit(SWARM);
    vector<double> gBest(NUM_PROD);
    double gBestFit = 1e18, gCost = 0, gMk = 0;
    int gViol = 0;

    for (int i = 0; i < SWARM; i++) {
        for (int p = 0; p < NUM_PROD; p++) {
            pos[i][p] = rand01() * (NUM_MACH - 0.01);
            vel[i][p] = (rand01() * 2.0 - 1.0);
            pBest[i][p] = pos[i][p];
        }
        double c = 0, mk = 0; int v = 0;
        pBestFit[i] = evalProduction(pos[i], procTime, prodCost, machCap, c, mk, v);
        if (pBestFit[i] < gBestFit) {
            gBestFit = pBestFit[i]; gBest = pos[i]; gCost = c; gMk = mk; gViol = v;
        }
    }

    cout << "\nInitial gBest -> Cost: $" << fixed << setprecision(2) << gCost
         << " | Makespan: " << gMk << " hrs | Violations: " << gViol << "\n\n";

    for (int it = 1; it <= maxIter; it++) {
        for (int i = 0; i < SWARM; i++) {
            for (int p = 0; p < NUM_PROD; p++) {
                vel[i][p] = 0.7 * vel[i][p] + 1.5 * rand01() * (pBest[i][p] - pos[i][p])
                                            + 1.5 * rand01() * (gBest[p] - pos[i][p]);
                pos[i][p] += vel[i][p];
                if (pos[i][p] < 0) pos[i][p] = 0;
                if (pos[i][p] > NUM_MACH - 0.01) pos[i][p] = NUM_MACH - 0.01;
            }
            double c = 0, mk = 0; int v = 0;
            double fit = evalProduction(pos[i], procTime, prodCost, machCap, c, mk, v);
            if (fit < pBestFit[i]) {
                pBestFit[i] = fit; pBest[i] = pos[i];
                if (fit < gBestFit) {
                    gBestFit = fit; gBest = pos[i]; gCost = c; gMk = mk; gViol = v;
                }
            }
        }
        if (it == 1 || it % 20 == 0 || it == maxIter) {
            cout << "Iter " << setw(3) << it << " | Cost: $" << fixed << setprecision(2) << gCost
                 << " | Makespan: " << gMk << " hrs | Violations: " << gViol << "\n";
        }
    }

    cout << "\n=== Optimized Production Plan (gBest) ===\n";
    for (int p = 0; p < NUM_PROD; p++) {
        int m = min(NUM_MACH - 1, max(0, (int)floor(gBest[p])));
        cout << "  Product P" << (p + 1) << " -> Machine M" << (m + 1)
             << " (Time=" << procTime[p][m] << "h, Cost=$" << prodCost[p][m] << ")\n";
    }
    cout << "Total Cost     : $" << gCost << "\n";
    cout << "Completion Time: " << gMk << " hrs (Violations=" << gViol << ")\n";

    return 0;
}
