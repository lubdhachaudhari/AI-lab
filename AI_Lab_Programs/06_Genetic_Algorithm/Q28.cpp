/*
 * Problem 28: Cloud VM Task Allocation using Genetic Algorithm
 * Description:
 *   10 Virtual Machines and 20 computational tasks with CPU and memory needs.
 *   Chromosome: array of 20 integers indicating VM assignment (0..9).
 *   Fitness maximizes balanced CPU & memory utilization and penalizes overloaded VMs.
 *   Compares resource utilization before and after optimization.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int NUM_VM = 10;
const int NUM_TASK = 20;

struct VM {
    double cpuCap;
    double memCap;
};

struct Task {
    double cpuReq;
    double memReq;
};

double evaluateAllocation(const vector<int>& alloc, const vector<VM>& vms,
                          const vector<Task>& tasks, double& imbalance, int& overloads) {
    vector<double> usedCpu(NUM_VM, 0.0), usedMem(NUM_VM, 0.0);
    for (int t = 0; t < NUM_TASK; t++) {
        usedCpu[alloc[t]] += tasks[t].cpuReq;
        usedMem[alloc[t]] += tasks[t].memReq;
    }

    overloads = 0;
    double penalty = 0.0;
    double sumUtil = 0.0;
    vector<double> utils(NUM_VM);

    for (int v = 0; v < NUM_VM; v++) {
        double cu = usedCpu[v] / vms[v].cpuCap;
        double mu = usedMem[v] / vms[v].memCap;
        if (usedCpu[v] > vms[v].cpuCap) {
            overloads++;
            penalty += (usedCpu[v] - vms[v].cpuCap) * 50.0;
        }
        if (usedMem[v] > vms[v].memCap) {
            overloads++;
            penalty += (usedMem[v] - vms[v].memCap) * 50.0;
        }
        utils[v] = 0.5 * (cu + mu);
        sumUtil += utils[v];
    }

    double meanUtil = sumUtil / NUM_VM;
    double var = 0.0;
    for (int v = 0; v < NUM_VM; v++) {
        var += pow(utils[v] - meanUtil, 2);
    }
    imbalance = sqrt(var / NUM_VM);

    return 1000.0 / (1.0 + imbalance * 100.0 + penalty);
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q28: Cloud VM Task Allocation (Genetic Algorithm)\n";
    cout << "====================================================\n";
    cout << "1. Run with built-in 10 VMs and 20 tasks\n";
    cout << "2. Enter custom generation count (>= 10)\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    int generations = 100;
    if (choice == 2) {
        cout << "Enter generations (>= 10): ";
        while (!(cin >> generations) || generations < 10) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input: ";
        }
    }

    vector<VM> vms(NUM_VM, {100.0, 128.0});
    vector<Task> tasks(NUM_TASK);
    for (int t = 0; t < NUM_TASK; t++) {
        tasks[t].cpuReq = 15.0 + (t * 7) % 25;
        tasks[t].memReq = 16.0 + (t * 11) % 32;
    }

    const int POP_SIZE = 60;
    vector<vector<int>> pop(POP_SIZE, vector<int>(NUM_TASK));
    for (int i = 0; i < POP_SIZE; i++) {
        for (int t = 0; t < NUM_TASK; t++) pop[i][t] = rand() % NUM_VM;
    }

    double initImb = 0;
    int initOver = 0;
    vector<int> initChrom = pop[0];
    double initFit = evaluateAllocation(pop[0], vms, tasks, initImb, initOver);

    vector<int> bestChrom = initChrom;
    double bestFit = initFit, bestImb = initImb;
    int bestOver = initOver;

    cout << "\nBefore Optimization (Initial Solution):\n";
    cout << "  Load Imbalance = " << fixed << setprecision(4) << initImb
         << " | Overloaded VMs = " << initOver << " | Fitness = " << initFit << "\n\n";

    cout << "--- GA Generation Progress ---\n";
    for (int gen = 1; gen <= generations; gen++) {
        vector<double> fit(POP_SIZE);
        for (int i = 0; i < POP_SIZE; i++) {
            double imb = 0; int ov = 0;
            fit[i] = evaluateAllocation(pop[i], vms, tasks, imb, ov);
            if (fit[i] > bestFit) {
                bestFit = fit[i]; bestChrom = pop[i]; bestImb = imb; bestOver = ov;
            }
        }

        if (gen == 1 || gen % 20 == 0 || gen == generations) {
            cout << "Gen " << setw(3) << gen << " | Imbalance: " << fixed << setprecision(4)
                 << bestImb << " | Overloads: " << bestOver << " | Fitness: " << bestFit << "\n";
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
            vector<int> child(NUM_TASK);
            for (int t = 0; t < NUM_TASK; t++) {
                child[t] = (rand() % 2 == 0) ? pop[p1][t] : pop[p2][t];
                if ((double)rand() / RAND_MAX < 0.10) child[t] = rand() % NUM_VM;
            }
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n=== Optimized VM Task Allocation ===\n";
    vector<double> usedCpu(NUM_VM, 0), usedMem(NUM_VM, 0);
    for (int t = 0; t < NUM_TASK; t++) {
        usedCpu[bestChrom[t]] += tasks[t].cpuReq;
        usedMem[bestChrom[t]] += tasks[t].memReq;
    }
    for (int v = 0; v < NUM_VM; v++) {
        cout << "  VM_" << setw(2) << (v + 1) << ": CPU " << setw(5) << usedCpu[v] << "/" << vms[v].cpuCap
             << " | Mem " << setw(5) << usedMem[v] << "/" << vms[v].memCap << "\n";
    }
    cout << "\nAfter Optimization:\n";
    cout << "  Load Imbalance = " << fixed << setprecision(4) << bestImb
         << " | Overloaded VMs = " << bestOver << " | Fitness = " << bestFit << "\n";

    return 0;
}
