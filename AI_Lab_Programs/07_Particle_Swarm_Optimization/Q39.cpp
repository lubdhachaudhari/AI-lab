/*
 * Problem 39: Economic Load Dispatch using PSO
 * Description:
 *   5 power generators with min/max capacity bounds and quadratic cost curves.
 *   Each particle represents power outputs [P1, P2, P3, P4, P5].
 *   Minimizes total generation cost while satisfying the electricity demand.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int N_GEN = 5;

struct Gen {
    double pMin, pMax, a, b, c;
};

double rand01() { return (double)rand() / RAND_MAX; }

double evalELD(const vector<double>& P, const vector<Gen>& gens, double demand, double& cost, double& totalP) {
    cost = 0.0;
    totalP = 0.0;
    for (int i = 0; i < N_GEN; i++) {
        totalP += P[i];
        cost += gens[i].a * P[i] * P[i] + gens[i].b * P[i] + gens[i].c;
    }
    return cost + fabs(totalP - demand) * 250.0;
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q39: Economic Load Dispatch (PSO)\n";
    cout << "====================================================\n";
    cout << "Enter electricity demand in MW (400-900, or 1 for default 650 MW): ";

    double demand;
    while (!(cin >> demand) || demand <= 0) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input: ";
    }
    if (fabs(demand - 1.0) < 1e-6) demand = 650.0;

    vector<Gen> gens = {
        {50, 200, 0.008, 7.0, 100},
        {40, 180, 0.010, 6.5, 120},
        {60, 250, 0.006, 7.5, 150},
        {30, 150, 0.012, 6.0, 90},
        {50, 220, 0.007, 7.2, 110}
    };

    const int SWARM = 40, MAX_ITER = 150;
    vector<vector<double>> pos(SWARM, vector<double>(N_GEN));
    vector<vector<double>> vel(SWARM, vector<double>(N_GEN));
    vector<vector<double>> pBest(SWARM, vector<double>(N_GEN));
    vector<double> pBestFit(SWARM);
    vector<double> gBest(N_GEN);
    double gBestFit = 1e18, gCost = 0, gPow = 0;

    for (int i = 0; i < SWARM; i++) {
        for (int g = 0; g < N_GEN; g++) {
            pos[i][g] = gens[g].pMin + rand01() * (gens[g].pMax - gens[g].pMin);
            vel[i][g] = (rand01() * 2.0 - 1.0) * 15.0;
            pBest[i][g] = pos[i][g];
        }
        double c = 0, p = 0;
        pBestFit[i] = evalELD(pos[i], gens, demand, c, p);
        if (pBestFit[i] < gBestFit) { gBestFit = pBestFit[i]; gBest = pos[i]; gCost = c; gPow = p; }
    }

    cout << "\nInitial gBest Power: " << fixed << setprecision(2) << gPow << " MW | Cost: $" << gCost << "\n\n";
    for (int it = 1; it <= MAX_ITER; it++) {
        double w = 0.75 - 0.35 * ((double)it / MAX_ITER);
        for (int i = 0; i < SWARM; i++) {
            for (int g = 0; g < N_GEN; g++) {
                vel[i][g] = w * vel[i][g] + 1.5 * rand01() * (pBest[i][g] - pos[i][g])
                                          + 1.5 * rand01() * (gBest[g] - pos[i][g]);
                pos[i][g] += vel[i][g];
                if (pos[i][g] < gens[g].pMin) { pos[i][g] = gens[g].pMin; vel[i][g] = 0; }
                if (pos[i][g] > gens[g].pMax) { pos[i][g] = gens[g].pMax; vel[i][g] = 0; }
            }
            double c = 0, p = 0;
            double fit = evalELD(pos[i], gens, demand, c, p);
            if (fit < pBestFit[i]) {
                pBestFit[i] = fit; pBest[i] = pos[i];
                if (fit < gBestFit) { gBestFit = fit; gBest = pos[i]; gCost = c; gPow = p; }
            }
        }
        if (it == 1 || it % 30 == 0 || it == MAX_ITER) {
            cout << "Iter " << setw(3) << it << " | gBest Power: " << fixed << setprecision(2)
                 << gPow << " MW | Cost: $" << gCost << "\n";
        }
    }

    cout << "\n=== Minimum-Cost Power Generation Schedule ===\n";
    for (int g = 0; g < N_GEN; g++) {
        cout << "  Generator " << (g + 1) << ": " << fixed << setprecision(2) << gBest[g] << " MW\n";
    }
    cout << "Total Power Output    : " << gPow << " MW (Demand = " << demand << " MW)\n";
    cout << "Total Generation Cost : $" << gCost << "\n";

    return 0;
}
