/*
 * Problem 26: Electric Vehicle Delivery Routing using Genetic Algorithm
 * Description:
 *   10 electric vehicles deliver packages to 30 customers.
 *   Each EV has a package capacity and battery energy limit.
 *   Chromosome: customer-to-EV assignment vector of length 30 (values 0..9).
 *   Minimizes total energy consumption while penalizing capacity/battery violations.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int NUM_EV = 10;
const int NUM_CUST = 30;

struct EV {
    double maxLoad;
    double batteryCap;
};

struct Customer {
    double x, y;
    double demand;
};

double evaluateEVRoutes(const vector<int>& assign, const vector<EV>& evs,
                        const vector<Customer>& cust, double& pureEnergy, int& violations) {
    vector<vector<int>> routes(NUM_EV);
    for (int c = 0; c < NUM_CUST; c++) {
        routes[assign[c]].push_back(c);
    }

    pureEnergy = 0.0;
    violations = 0;
    double penalty = 0.0;

    for (int v = 0; v < NUM_EV; v++) {
        double load = 0.0;
        double energy = 0.0;
        double cx = 50.0, cy = 50.0; // Depot at (50, 50)

        for (size_t i = 0; i < routes[v].size(); i++) {
            int cid = routes[v][i];
            load += cust[cid].demand;
            double d = sqrt(pow(cust[cid].x - cx, 2) + pow(cust[cid].y - cy, 2));
            energy += d * 0.6; // 0.6 kWh per unit distance
            cx = cust[cid].x;
            cy = cust[cid].y;
        }
        if (!routes[v].empty()) {
            double dBack = sqrt(pow(50.0 - cx, 2) + pow(50.0 - cy, 2));
            energy += dBack * 0.6;
        }

        pureEnergy += energy;
        if (load > evs[v].maxLoad) {
            violations++;
            penalty += (load - evs[v].maxLoad) * 50.0;
        }
        if (energy > evs[v].batteryCap) {
            violations++;
            penalty += (energy - evs[v].batteryCap) * 50.0;
        }
    }

    return 100000.0 / (1.0 + pureEnergy + penalty);
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q26: EV Delivery Routing (Genetic Algorithm)\n";
    cout << "====================================================\n";
    cout << "1. Run with built-in 10 EVs and 30 customers\n";
    cout << "2. Enter custom generation count (>= 10)\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    int generations = 120;
    if (choice == 2) {
        cout << "Enter generations (>= 10): ";
        while (!(cin >> generations) || generations < 10) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input: ";
        }
    }

    vector<EV> evs(NUM_EV, {80.0, 180.0});
    vector<Customer> cust(NUM_CUST);
    for (int i = 0; i < NUM_CUST; i++) {
        cust[i].x = 15.0 + (i * 17) % 75;
        cust[i].y = 15.0 + (i * 23) % 75;
        cust[i].demand = 10.0 + (i % 4) * 5.0;
    }

    const int POP_SIZE = 60;
    vector<vector<int>> pop(POP_SIZE, vector<int>(NUM_CUST));
    for (int i = 0; i < POP_SIZE; i++) {
        for (int c = 0; c < NUM_CUST; c++) pop[i][c] = rand() % NUM_EV;
    }

    double initEnergy = 0;
    int initViol = 0;
    vector<int> initBest = pop[0];
    double initFit = evaluateEVRoutes(pop[0], evs, cust, initEnergy, initViol);
    for (int i = 1; i < POP_SIZE; i++) {
        double e = 0; int v = 0;
        double f = evaluateEVRoutes(pop[i], evs, cust, e, v);
        if (f > initFit) {
            initFit = f; initEnergy = e; initViol = v; initBest = pop[i];
        }
    }

    cout << "\nInitial Best Energy: " << fixed << setprecision(2) << initEnergy
         << " kWh (Constraint Violations = " << initViol << ")\n\n";

    vector<int> bestChrom = initBest;
    double bestFit = initFit, bestEnergy = initEnergy;
    int bestViol = initViol;

    cout << "--- GA Optimization Progress ---\n";
    for (int gen = 1; gen <= generations; gen++) {
        vector<double> fit(POP_SIZE);
        for (int i = 0; i < POP_SIZE; i++) {
            double e = 0; int v = 0;
            fit[i] = evaluateEVRoutes(pop[i], evs, cust, e, v);
            if (fit[i] > bestFit) {
                bestFit = fit[i]; bestChrom = pop[i]; bestEnergy = e; bestViol = v;
            }
        }

        if (gen == 1 || gen % 20 == 0 || gen == generations) {
            cout << "Gen " << setw(3) << gen << " | Energy: " << fixed << setprecision(2)
                 << bestEnergy << " kWh | Violations: " << bestViol
                 << " | Fitness: " << setprecision(4) << bestFit << "\n";
        }

        vector<vector<int>> nextPop;
        nextPop.push_back(bestChrom);
        while ((int)nextPop.size() < POP_SIZE) {
            int p1 = rand() % POP_SIZE, p2 = rand() % POP_SIZE;
            for (int k = 0; k < 2; k++) {
                int c1 = rand() % POP_SIZE, c2 = rand() % POP_SIZE;
                if (fit[c1] > fit[p1]) p1 = c1;
                if (fit[c2] > fit[p2]) p2 = c2;
            }
            vector<int> child(NUM_CUST);
            for (int c = 0; c < NUM_CUST; c++) {
                child[c] = (rand() % 2 == 0) ? pop[p1][c] : pop[p2][c];
                if ((double)rand() / RAND_MAX < 0.08) child[c] = rand() % NUM_EV;
            }
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n=== Optimized EV Delivery Allocation ===\n";
    for (int v = 0; v < NUM_EV; v++) {
        cout << "  EV_" << (v + 1) << ": Depot";
        for (int c = 0; c < NUM_CUST; c++) {
            if (bestChrom[c] == v) cout << " -> C" << (c + 1);
        }
        cout << " -> Depot\n";
    }
    cout << "Total Energy Consumption: " << fixed << setprecision(2) << bestEnergy << " kWh\n";
    cout << "Constraint Violations   : " << bestViol << "\n";

    return 0;
}
