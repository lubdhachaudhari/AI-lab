/*
 * Problem 30: Economic Load Dispatch using Genetic Algorithm
 * Description:
 *   5 power generators with different min/max capacities and operating cost
 *   coefficients. Determines generator outputs to satisfy a specified
 *   electricity demand while minimizing total generation cost.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int NUM_GEN = 5;

struct Generator {
    double pMin, pMax;
    double a, b, c; // Cost = a*P^2 + b*P + c
};

double evaluateDispatch(const vector<double>& P, const vector<Generator>& gens,
                        double demand, double& pureCost, double& totalPower) {
    pureCost = 0.0;
    totalPower = 0.0;
    for (int i = 0; i < NUM_GEN; i++) {
        totalPower += P[i];
        pureCost += gens[i].a * P[i] * P[i] + gens[i].b * P[i] + gens[i].c;
    }
    double mismatch = fabs(totalPower - demand);
    double penalty = mismatch * 200.0;
    return 1000000.0 / (1.0 + pureCost + penalty);
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q30: Economic Load Dispatch (Genetic Algorithm)\n";
    cout << "====================================================\n";
    cout << "Enter required electricity demand in MW (recommended 400 to 900, or 1 for default 650 MW): ";

    double demand;
    while (!(cin >> demand) || demand <= 0) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid demand. Enter positive MW: ";
    }
    if (fabs(demand - 1.0) < 1e-6) demand = 650.0;

    vector<Generator> gens = {
        {50,  200, 0.008, 7.0,  100},
        {40,  180, 0.010, 6.5,  120},
        {60,  250, 0.006, 7.5,  150},
        {30,  150, 0.012, 6.0,  90},
        {50,  220, 0.007, 7.2,  110}
    };

    double minCap = 0, maxCap = 0;
    for (int i = 0; i < NUM_GEN; i++) {
        minCap += gens[i].pMin;
        maxCap += gens[i].pMax;
    }
    if (demand < minCap || demand > maxCap) {
        cout << "Demand " << demand << " MW is outside total capacity [" << minCap << ", " << maxCap << "] MW.\n";
        return 1;
    }

    const int POP_SIZE = 70;
    const int GENERATIONS = 150;
    vector<vector<double>> pop(POP_SIZE, vector<double>(NUM_GEN));

    for (int i = 0; i < POP_SIZE; i++) {
        for (int g = 0; g < NUM_GEN; g++) {
            pop[i][g] = gens[g].pMin + ((double)rand() / RAND_MAX) * (gens[g].pMax - gens[g].pMin);
        }
    }

    double initCost = 0, initPow = 0;
    vector<double> bestP = pop[0];
    double bestFit = evaluateDispatch(pop[0], gens, demand, initCost, initPow);
    double bestCost = initCost, bestPow = initPow;

    cout << "\nInitial Candidate -> Power: " << fixed << setprecision(2) << initPow
         << " MW | Cost: $" << initCost << "\n\n";
    cout << "--- Generation Progress ---\n";

    for (int gen = 1; gen <= GENERATIONS; gen++) {
        vector<double> fit(POP_SIZE);
        for (int i = 0; i < POP_SIZE; i++) {
            double c = 0, p = 0;
            fit[i] = evaluateDispatch(pop[i], gens, demand, c, p);
            if (fit[i] > bestFit) {
                bestFit = fit[i]; bestP = pop[i]; bestCost = c; bestPow = p;
            }
        }

        if (gen == 1 || gen % 30 == 0 || gen == GENERATIONS) {
            cout << "Gen " << setw(3) << gen << " | Total Power: " << fixed << setprecision(2)
                 << bestPow << " MW | Cost: $" << bestCost << "\n";
        }

        vector<vector<double>> nextPop;
        nextPop.push_back(bestP);
        while ((int)nextPop.size() < POP_SIZE) {
            int p1 = rand() % POP_SIZE, p2 = rand() % POP_SIZE;
            for (int k = 0; k < 2; k++) {
                int c1 = rand() % POP_SIZE, c2 = rand() % POP_SIZE;
                if (fit[c1] > fit[p1]) p1 = c1;
                if (fit[c2] > fit[p2]) p2 = c2;
            }
            vector<double> child(NUM_GEN);
            double alpha = (double)rand() / RAND_MAX;
            for (int g = 0; g < NUM_GEN; g++) {
                child[g] = alpha * pop[p1][g] + (1.0 - alpha) * pop[p2][g];
                if ((double)rand() / RAND_MAX < 0.25) {
                    child[g] += (((double)rand() / RAND_MAX) * 30.0 - 15.0);
                }
                if (child[g] < gens[g].pMin) child[g] = gens[g].pMin;
                if (child[g] > gens[g].pMax) child[g] = gens[g].pMax;
            }
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n=== Minimum-Cost Power Generation Schedule (Target = " << demand << " MW) ===\n";
    for (int g = 0; g < NUM_GEN; g++) {
        double gCost = gens[g].a * bestP[g] * bestP[g] + gens[g].b * bestP[g] + gens[g].c;
        cout << "  Generator G" << (g + 1) << ": " << fixed << setprecision(2) << setw(6) << bestP[g]
             << " MW (Bounds [" << gens[g].pMin << ", " << gens[g].pMax << "]) | Cost = $" << gCost << "\n";
    }
    cout << "Total Generated Power : " << bestPow << " MW\n";
    cout << "Total Generation Cost : $" << bestCost << "\n";

    return 0;
}
