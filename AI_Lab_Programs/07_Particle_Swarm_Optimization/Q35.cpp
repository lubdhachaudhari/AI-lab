/*
 * Problem 35: Traffic Signal Timing Optimization using Particle Swarm Optimization (PSO)
 * Description:
 *   4 interconnected traffic signals. Each particle represents 4 green durations.
 *   Updates velocity and position using inertia weight w, cognitive c1, social c2,
 *   tracks pBest and gBest, enforces [minGreen, maxGreen] bounds, and plots
 *   fitness improvement over iterations.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int DIM = 4;
const double MIN_G = 15.0, MAX_G = 60.0, CYCLE = 120.0;

double avgWaitTime(const vector<double>& g, const double vol[DIM]) {
    double totalW = 0.0, totalV = 0.0;
    for (int i = 0; i < DIM; i++) {
        double red = CYCLE - g[i];
        double cap = (g[i] / CYCLE) * 1.1;
        double overflow = max(0.0, vol[i] - cap);
        double w = (red * red) / (2.0 * CYCLE) + overflow * 120.0;
        totalW += w * vol[i];
        totalV += vol[i];
    }
    double sumG = g[0] + g[1] + g[2] + g[3];
    return (totalW / totalV) + fabs(sumG - 140.0) * 0.15;
}

double rand01() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q35: Traffic Signal Optimization (PSO)\n";
    cout << "====================================================\n";
    cout << "Enter number of PSO iterations (e.g., 80, or 1 for default 80): ";

    int maxIter;
    while (!(cin >> maxIter) || maxIter < 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input: ";
    }
    if (maxIter == 1) maxIter = 80;

    double vol[DIM] = {0.42, 0.25, 0.36, 0.18};
    const int SWARM = 25;
    const double w = 0.72, c1 = 1.49, c2 = 1.49;

    vector<vector<double>> pos(SWARM, vector<double>(DIM));
    vector<vector<double>> vel(SWARM, vector<double>(DIM));
    vector<vector<double>> pBest(SWARM, vector<double>(DIM));
    vector<double> pBestVal(SWARM);

    vector<double> gBest(DIM);
    double gBestVal = 1e18;

    for (int i = 0; i < SWARM; i++) {
        for (int d = 0; d < DIM; d++) {
            pos[i][d] = MIN_G + rand01() * (MAX_G - MIN_G);
            vel[i][d] = (rand01() * 2.0 - 1.0) * 5.0;
            pBest[i][d] = pos[i][d];
        }
        pBestVal[i] = avgWaitTime(pos[i], vol);
        if (pBestVal[i] < gBestVal) {
            gBestVal = pBestVal[i];
            gBest = pos[i];
        }
    }

    cout << "\nInitial Sample Particle 0: (" << fixed << setprecision(1)
         << pos[0][0] << ", " << pos[0][1] << ", " << pos[0][2] << ", " << pos[0][3]
         << ") | Initial gBest Wait = " << setprecision(2) << gBestVal << "s\n\n";

    cout << "--- PSO Convergence (gBest over Iterations) ---\n";
    for (int it = 1; it <= maxIter; it++) {
        for (int i = 0; i < SWARM; i++) {
            for (int d = 0; d < DIM; d++) {
                double r1 = rand01(), r2 = rand01();
                vel[i][d] = w * vel[i][d] + c1 * r1 * (pBest[i][d] - pos[i][d])
                                          + c2 * r2 * (gBest[d] - pos[i][d]);
                pos[i][d] += vel[i][d];
                if (pos[i][d] < MIN_G) { pos[i][d] = MIN_G; vel[i][d] = 0; }
                if (pos[i][d] > MAX_G) { pos[i][d] = MAX_G; vel[i][d] = 0; }
            }
            double val = avgWaitTime(pos[i], vol);
            if (val < pBestVal[i]) {
                pBestVal[i] = val;
                pBest[i] = pos[i];
                if (val < gBestVal) {
                    gBestVal = val;
                    gBest = pos[i];
                }
            }
        }

        if (it == 1 || it % 10 == 0 || it == maxIter) {
            int stars = max(1, (int)(300.0 / gBestVal));
            cout << "Iter " << setw(3) << it << " | gBest Avg Wait: " << fixed << setprecision(2)
                 << setw(6) << gBestVal << "s | ";
            for (int s = 0; s < min(stars, 25); s++) cout << "*";
            cout << "\n";
        }
    }

    cout << "\nFinal Particle 0 pBest Wait: " << pBestVal[0] << "s\n";
    cout << "=== Optimized Traffic Signal Timings (gBest) ===\n";
    for (int d = 0; d < DIM; d++) {
        cout << "  Signal " << (d + 1) << " Green Duration: " << fixed << setprecision(2) << gBest[d] << " sec\n";
    }
    cout << "Minimum Average Waiting Time: " << gBestVal << " sec\n";

    return 0;
}
