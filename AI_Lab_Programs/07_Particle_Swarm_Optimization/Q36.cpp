/*
 * Problem 36: Electric Vehicle Fleet Energy Optimization using PSO
 * Description:
 *   10 electric vehicles delivering packages to 30 customers.
 *   Each particle has 30 continuous dimensions mapped via rounding to EV index (0..9).
 *   Minimizes total energy consumption while respecting vehicle load & battery limits.
 *   Compares energy consumption before and after PSO optimization.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int NUM_EV = 10;
const int NUM_CUST = 30;

struct Customer {
    double x, y, demand;
};

double rand01() { return (double)rand() / RAND_MAX; }

double evaluateEVPSO(const vector<double>& pos, const vector<Customer>& cust,
                     double& rawEnergy, int& violations) {
    vector<vector<int>> routes(NUM_EV);
    for (int c = 0; c < NUM_CUST; c++) {
        int ev = (int)floor(pos[c]);
        if (ev < 0) ev = 0;
        if (ev >= NUM_EV) ev = NUM_EV - 1;
        routes[ev].push_back(c);
    }

    rawEnergy = 0.0;
    violations = 0;
    double penalty = 0.0;
    const double MAX_LOAD = 80.0, MAX_BATT = 180.0;

    for (int v = 0; v < NUM_EV; v++) {
        double load = 0.0, energy = 0.0;
        double cx = 50.0, cy = 50.0;
        for (size_t i = 0; i < routes[v].size(); i++) {
            int cid = routes[v][i];
            load += cust[cid].demand;
            double d = sqrt(pow(cust[cid].x - cx, 2) + pow(cust[cid].y - cy, 2));
            energy += d * 0.6;
            cx = cust[cid].x;
            cy = cust[cid].y;
        }
        if (!routes[v].empty()) {
            energy += sqrt(pow(50.0 - cx, 2) + pow(50.0 - cy, 2)) * 0.6;
        }
        rawEnergy += energy;
        if (load > MAX_LOAD) { violations++; penalty += (load - MAX_LOAD) * 40.0; }
        if (energy > MAX_BATT) { violations++; penalty += (energy - MAX_BATT) * 40.0; }
    }
    return rawEnergy + penalty;
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q36: EV Fleet Energy Optimization (PSO)\n";
    cout << "====================================================\n";
    cout << "Enter number of PSO iterations (e.g., 100, or 1 for default 100): ";

    int maxIter;
    while (!(cin >> maxIter) || maxIter < 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input: ";
    }
    if (maxIter == 1) maxIter = 100;

    vector<Customer> cust(NUM_CUST);
    for (int i = 0; i < NUM_CUST; i++) {
        cust[i].x = 15.0 + (i * 17) % 75;
        cust[i].y = 15.0 + (i * 23) % 75;
        cust[i].demand = 10.0 + (i % 4) * 5.0;
    }

    const int SWARM = 35;
    vector<vector<double>> pos(SWARM, vector<double>(NUM_CUST));
    vector<vector<double>> vel(SWARM, vector<double>(NUM_CUST));
    vector<vector<double>> pBest(SWARM, vector<double>(NUM_CUST));
    vector<double> pBestFit(SWARM);
    vector<double> gBest(NUM_CUST);
    double gBestFit = 1e18, gBestEnergy = 0;
    int gBestViol = 0;

    for (int i = 0; i < SWARM; i++) {
        for (int d = 0; d < NUM_CUST; d++) {
            pos[i][d] = rand01() * (NUM_EV - 0.01);
            vel[i][d] = (rand01() * 2.0 - 1.0) * 1.5;
            pBest[i][d] = pos[i][d];
        }
        double e = 0; int v = 0;
        pBestFit[i] = evaluateEVPSO(pos[i], cust, e, v);
        if (pBestFit[i] < gBestFit) {
            gBestFit = pBestFit[i]; gBest = pos[i]; gBestEnergy = e; gBestViol = v;
        }
    }

    double initEnergy = gBestEnergy;
    int initViol = gBestViol;
    cout << "\nBefore Optimization -> Energy: " << fixed << setprecision(2)
         << initEnergy << " kWh (Violations = " << initViol << ")\n\n";
    cout << "--- PSO Iterations ---\n";

    for (int it = 1; it <= maxIter; it++) {
        double w = 0.75 - 0.3 * ((double)it / maxIter);
        for (int i = 0; i < SWARM; i++) {
            for (int d = 0; d < NUM_CUST; d++) {
                double r1 = rand01(), r2 = rand01();
                vel[i][d] = w * vel[i][d] + 1.5 * r1 * (pBest[i][d] - pos[i][d])
                                          + 1.5 * r2 * (gBest[d] - pos[i][d]);
                pos[i][d] += vel[i][d];
                if (pos[i][d] < 0.0) pos[i][d] = 0.0;
                if (pos[i][d] > NUM_EV - 0.01) pos[i][d] = NUM_EV - 0.01;
            }
            double e = 0; int v = 0;
            double fit = evaluateEVPSO(pos[i], cust, e, v);
            if (fit < pBestFit[i]) {
                pBestFit[i] = fit; pBest[i] = pos[i];
                if (fit < gBestFit) {
                    gBestFit = fit; gBest = pos[i]; gBestEnergy = e; gBestViol = v;
                }
            }
        }
        if (it == 1 || it % 20 == 0 || it == maxIter) {
            cout << "Iter " << setw(3) << it << " | gBest Energy: " << fixed << setprecision(2)
                 << gBestEnergy << " kWh | Violations: " << gBestViol << "\n";
        }
    }

    cout << "\n=== Optimal EV Delivery Solution (gBest) ===\n";
    for (int v = 0; v < NUM_EV; v++) {
        cout << "  EV_" << (v + 1) << ": ";
        for (int c = 0; c < NUM_CUST; c++) {
            int ev = min(NUM_EV - 1, max(0, (int)floor(gBest[c])));
            if (ev == v) cout << "C" << (c + 1) << " ";
        }
        cout << "\n";
    }
    cout << "Energy Before Optimization : " << fixed << setprecision(2) << initEnergy << " kWh\n";
    cout << "Energy After Optimization  : " << gBestEnergy << " kWh (Violations = " << gBestViol << ")\n";

    return 0;
}
