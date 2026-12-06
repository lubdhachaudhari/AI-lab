/*
 * Problem 29: Traffic Signal Green Duration Optimization using Genetic Algorithm
 * Description:
 *   4 interconnected traffic signals with different directional traffic volumes.
 *   Chromosome: 4 green signal durations [minGreen, maxGreen].
 *   Fitness minimizes average vehicle waiting time across all 4 intersections.
 *   Compares initial vs optimized signal timings.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int NUM_SIG = 4;
const double MIN_GREEN = 15.0;
const double MAX_GREEN = 60.0;
const double CYCLE_TIME = 120.0;

// Webster-inspired delay model for average waiting time (seconds)
double calcAvgWaitingTime(const vector<double>& green, const double arrivalRate[NUM_SIG]) {
    double totalWait = 0.0;
    double totalFlow = 0.0;
    for (int i = 0; i < NUM_SIG; i++) {
        double g = green[i];
        double red = CYCLE_TIME - g;
        // Higher arrival rate needs longer green; too-short green causes queue overflow
        double capacityRatio = (g / CYCLE_TIME) * 1.1; // saturation flow factor
        double overflow = max(0.0, arrivalRate[i] - capacityRatio);
        double wait = (red * red) / (2.0 * CYCLE_TIME) + overflow * 120.0;
        totalWait += wait * arrivalRate[i];
        totalFlow += arrivalRate[i];
    }
    // Coordination bonus when sum of green phases balances cycle
    double sumG = green[0] + green[1] + green[2] + green[3];
    double balancePenalty = fabs(sumG - 140.0) * 0.15;
    return (totalWait / totalFlow) + balancePenalty;
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q29: Traffic Signal Optimization (Genetic Alg.)\n";
    cout << "====================================================\n";
    cout << "1. Use built-in 4-intersection traffic volumes\n";
    cout << "2. Enter custom arrival rates (0.1 to 0.5) for 4 signals\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    double arrivalRate[NUM_SIG] = {0.42, 0.25, 0.36, 0.18};
    if (choice == 2) {
        for (int i = 0; i < NUM_SIG; i++) {
            cout << "Arrival rate for Signal " << (i + 1) << " (0.1 - 0.5): ";
            while (!(cin >> arrivalRate[i]) || arrivalRate[i] <= 0.0 || arrivalRate[i] > 0.8) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input. Enter value in (0, 0.8]: ";
            }
        }
    }

    vector<double> initialTiming = {30.0, 30.0, 30.0, 30.0};
    double initialWait = calcAvgWaitingTime(initialTiming, arrivalRate);

    const int POP_SIZE = 50;
    const int GENERATIONS = 100;
    vector<vector<double>> pop(POP_SIZE, vector<double>(NUM_SIG));
    for (int i = 0; i < POP_SIZE; i++) {
        for (int s = 0; s < NUM_SIG; s++) {
            pop[i][s] = MIN_GREEN + ((double)rand() / RAND_MAX) * (MAX_GREEN - MIN_GREEN);
        }
    }

    vector<double> bestTiming = initialTiming;
    double bestWait = initialWait;

    cout << "\nInitial Equal Timings (30s each) -> Avg Waiting Time: "
         << fixed << setprecision(2) << initialWait << " sec\n\n";
    cout << "--- GA Generation Progress ---\n";

    for (int gen = 1; gen <= GENERATIONS; gen++) {
        vector<double> waits(POP_SIZE);
        for (int i = 0; i < POP_SIZE; i++) {
            waits[i] = calcAvgWaitingTime(pop[i], arrivalRate);
            if (waits[i] < bestWait) {
                bestWait = waits[i];
                bestTiming = pop[i];
            }
        }

        if (gen == 1 || gen % 20 == 0 || gen == GENERATIONS) {
            cout << "Gen " << setw(3) << gen << " | Best Avg Wait: " << fixed << setprecision(2)
                 << bestWait << " sec | Fitness: " << setprecision(5) << (1.0 / bestWait) << "\n";
        }

        vector<vector<double>> nextPop;
        nextPop.push_back(bestTiming);
        while ((int)nextPop.size() < POP_SIZE) {
            int p1 = rand() % POP_SIZE, p2 = rand() % POP_SIZE;
            for (int k = 0; k < 2; k++) {
                int c1 = rand() % POP_SIZE, c2 = rand() % POP_SIZE;
                if (waits[c1] < waits[p1]) p1 = c1;
                if (waits[c2] < waits[p2]) p2 = c2;
            }
            vector<double> child(NUM_SIG);
            double alpha = (double)rand() / RAND_MAX;
            for (int s = 0; s < NUM_SIG; s++) {
                child[s] = alpha * pop[p1][s] + (1.0 - alpha) * pop[p2][s];
                if ((double)rand() / RAND_MAX < 0.25) {
                    child[s] += (((double)rand() / RAND_MAX) * 10.0 - 5.0);
                }
                if (child[s] < MIN_GREEN) child[s] = MIN_GREEN;
                if (child[s] > MAX_GREEN) child[s] = MAX_GREEN;
            }
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n=== Optimized Signal Timings ===\n";
    for (int s = 0; s < NUM_SIG; s++) {
        cout << "  Signal " << (s + 1) << " (Volume=" << arrivalRate[s] << "): Initial = "
             << initialTiming[s] << "s -> Optimized = " << fixed << setprecision(2) << bestTiming[s] << "s\n";
    }
    cout << "Average Waiting Time reduced from " << initialWait << "s to " << bestWait << "s.\n";

    return 0;
}
