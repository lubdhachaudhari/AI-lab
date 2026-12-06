/*
 * Problem 41: Municipal Water Distribution Optimization using PSO
 * Description:
 *   Supplies water to 5 residential areas through 5 pumped pipelines.
 *   Each particle represents water flow allocations [f1..f5] (kL/hr).
 *   Minimizes total pumping energy while meeting minimum residential demands
 *   and respecting pipeline capacities.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int N_AREAS = 5;

double rand01() { return (double)rand() / RAND_MAX; }

double evalWaterPSO(const vector<double>& flow, const double demand[N_AREAS],
                    const double cap[N_AREAS], const double pumpCost[N_AREAS],
                    double& pureEnergy, int& viol) {
    pureEnergy = 0.0;
    viol = 0;
    double penalty = 0.0;
    for (int i = 0; i < N_AREAS; i++) {
        // Pumping energy increases quadratically with flow rate (friction head loss)
        pureEnergy += pumpCost[i] * flow[i] + 0.02 * flow[i] * flow[i];
        if (flow[i] < demand[i]) {
            viol++;
            penalty += (demand[i] - flow[i]) * 100.0;
        }
        if (flow[i] > cap[i]) {
            viol++;
            penalty += (flow[i] - cap[i]) * 100.0;
        }
    }
    return pureEnergy + penalty;
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q41: Water Distribution Optimization (PSO)\n";
    cout << "====================================================\n";
    cout << "1. Use built-in 5 residential area demands\n";
    cout << "2. Enter custom water demands (kL/hr) for 5 areas\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    double demand[N_AREAS] = {40, 55, 35, 65, 50};
    double cap[N_AREAS]    = {80, 90, 75, 100, 85};
    double pumpCost[N_AREAS] = {1.2, 1.5, 1.1, 1.8, 1.4};

    if (choice == 2) {
        for (int i = 0; i < N_AREAS; i++) {
            cout << "Demand for Area " << (i + 1) << " (max cap " << cap[i] << "): ";
            while (!(cin >> demand[i]) || demand[i] < 0 || demand[i] > cap[i]) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid demand (0 to " << cap[i] << "): ";
            }
        }
    }

    const int SWARM = 30, MAX_ITER = 100;
    vector<vector<double>> pos(SWARM, vector<double>(N_AREAS));
    vector<vector<double>> vel(SWARM, vector<double>(N_AREAS));
    vector<vector<double>> pBest(SWARM, vector<double>(N_AREAS));
    vector<double> pBestFit(SWARM);
    vector<double> gBest(N_AREAS);
    double gBestFit = 1e18, gEnergy = 0;
    int gViol = 0;

    for (int i = 0; i < SWARM; i++) {
        for (int d = 0; d < N_AREAS; d++) {
            pos[i][d] = rand01() * cap[d];
            vel[i][d] = (rand01() * 2.0 - 1.0) * 5.0;
            pBest[i][d] = pos[i][d];
        }
        double e = 0; int v = 0;
        pBestFit[i] = evalWaterPSO(pos[i], demand, cap, pumpCost, e, v);
        if (pBestFit[i] < gBestFit) { gBestFit = pBestFit[i]; gBest = pos[i]; gEnergy = e; gViol = v; }
    }

    cout << "\nInitial gBest Pumping Energy: " << fixed << setprecision(2) << gEnergy
         << " kWh (Violations = " << gViol << ")\n\n";

    for (int it = 1; it <= MAX_ITER; it++) {
        for (int i = 0; i < SWARM; i++) {
            for (int d = 0; d < N_AREAS; d++) {
                vel[i][d] = 0.7 * vel[i][d] + 1.5 * rand01() * (pBest[i][d] - pos[i][d])
                                            + 1.5 * rand01() * (gBest[d] - pos[i][d]);
                pos[i][d] += vel[i][d];
                if (pos[i][d] < 0) { pos[i][d] = 0; vel[i][d] = 0; }
                if (pos[i][d] > cap[d]) { pos[i][d] = cap[d]; vel[i][d] = 0; }
            }
            double e = 0; int v = 0;
            double fit = evalWaterPSO(pos[i], demand, cap, pumpCost, e, v);
            if (fit < pBestFit[i]) {
                pBestFit[i] = fit; pBest[i] = pos[i];
                if (fit < gBestFit) { gBestFit = fit; gBest = pos[i]; gEnergy = e; gViol = v; }
            }
        }
        if (it == 1 || it % 20 == 0 || it == MAX_ITER) {
            cout << "Iter " << setw(3) << it << " | gBest Energy: " << fixed << setprecision(2)
                 << gEnergy << " kWh | Violations: " << gViol << "\n";
        }
    }

    cout << "\n=== Energy-Efficient Water Distribution Plan ===\n";
    for (int d = 0; d < N_AREAS; d++) {
        cout << "  Area " << (d + 1) << ": Flow = " << fixed << setprecision(2) << gBest[d]
             << " kL/hr (Demand=" << demand[d] << ", Cap=" << cap[d] << ")\n";
    }
    cout << "Total Pumping Energy: " << gEnergy << " kWh\n";

    return 0;
}
