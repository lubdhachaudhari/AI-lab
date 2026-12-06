/*
 * Problem 37: Cloud VM Resource Allocation using PSO
 * Description:
 *   Distributes 20 tasks across 10 Virtual Machines while minimizing CPU/memory
 *   load imbalance and capacity violations.
 *   Displays pBest, gBest, and compares resource utilization before & after PSO.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int NUM_VM = 10;
const int NUM_TASK = 20;

double rand01() { return (double)rand() / RAND_MAX; }

double evaluateVMPSO(const vector<double>& pos, const double taskCpu[NUM_TASK], const double taskMem[NUM_TASK],
                     double& imbalance, int& overloads) {
    double uCpu[NUM_VM] = {0}, uMem[NUM_VM] = {0};
    const double CAP_CPU = 100.0, CAP_MEM = 128.0;

    for (int t = 0; t < NUM_TASK; t++) {
        int vm = min(NUM_VM - 1, max(0, (int)floor(pos[t])));
        uCpu[vm] += taskCpu[t];
        uMem[vm] += taskMem[t];
    }

    overloads = 0;
    double penalty = 0.0, sumU = 0.0;
    double util[NUM_VM];
    for (int v = 0; v < NUM_VM; v++) {
        if (uCpu[v] > CAP_CPU) { overloads++; penalty += (uCpu[v] - CAP_CPU) * 20.0; }
        if (uMem[v] > CAP_MEM) { overloads++; penalty += (uMem[v] - CAP_MEM) * 20.0; }
        util[v] = 0.5 * (uCpu[v] / CAP_CPU + uMem[v] / CAP_MEM);
        sumU += util[v];
    }
    double mean = sumU / NUM_VM, var = 0.0;
    for (int v = 0; v < NUM_VM; v++) var += pow(util[v] - mean, 2);
    imbalance = sqrt(var / NUM_VM);
    return imbalance * 100.0 + penalty;
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q37: Cloud VM Resource Allocation (PSO)\n";
    cout << "====================================================\n";
    cout << "Enter PSO iterations (e.g., 100, or 1 for default 100): ";

    int maxIter;
    while (!(cin >> maxIter) || maxIter < 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input: ";
    }
    if (maxIter == 1) maxIter = 100;

    double taskCpu[NUM_TASK], taskMem[NUM_TASK];
    for (int t = 0; t < NUM_TASK; t++) {
        taskCpu[t] = 15.0 + (t * 7) % 25;
        taskMem[t] = 16.0 + (t * 11) % 32;
    }

    const int SWARM = 35;
    vector<vector<double>> pos(SWARM, vector<double>(NUM_TASK));
    vector<vector<double>> vel(SWARM, vector<double>(NUM_TASK));
    vector<vector<double>> pBest(SWARM, vector<double>(NUM_TASK));
    vector<double> pBestFit(SWARM);
    vector<double> gBest(NUM_TASK);
    double gBestFit = 1e18, gImb = 0;
    int gOver = 0;

    for (int i = 0; i < SWARM; i++) {
        for (int t = 0; t < NUM_TASK; t++) {
            pos[i][t] = rand01() * (NUM_VM - 0.01);
            vel[i][t] = (rand01() * 2.0 - 1.0) * 1.5;
            pBest[i][t] = pos[i][t];
        }
        double imb = 0; int ov = 0;
        pBestFit[i] = evaluateVMPSO(pos[i], taskCpu, taskMem, imb, ov);
        if (pBestFit[i] < gBestFit) { gBestFit = pBestFit[i]; gBest = pos[i]; gImb = imb; gOver = ov; }
    }

    double initImb = gImb; int initOver = gOver;
    cout << "\nBefore Optimization -> Load Imbalance: " << fixed << setprecision(4) << initImb
         << " | Overloaded VMs: " << initOver << "\n\n";

    for (int it = 1; it <= maxIter; it++) {
        for (int i = 0; i < SWARM; i++) {
            for (int t = 0; t < NUM_TASK; t++) {
                vel[i][t] = 0.7 * vel[i][t] + 1.5 * rand01() * (pBest[i][t] - pos[i][t])
                                            + 1.5 * rand01() * (gBest[t] - pos[i][t]);
                pos[i][t] += vel[i][t];
                if (pos[i][t] < 0) pos[i][t] = 0;
                if (pos[i][t] > NUM_VM - 0.01) pos[i][t] = NUM_VM - 0.01;
            }
            double imb = 0; int ov = 0;
            double fit = evaluateVMPSO(pos[i], taskCpu, taskMem, imb, ov);
            if (fit < pBestFit[i]) {
                pBestFit[i] = fit; pBest[i] = pos[i];
                if (fit < gBestFit) { gBestFit = fit; gBest = pos[i]; gImb = imb; gOver = ov; }
            }
        }
        if (it == 1 || it % 20 == 0 || it == maxIter) {
            cout << "Iter " << setw(3) << it << " | gBest Imbalance: " << fixed << setprecision(4)
                 << gImb << " | Overloads: " << gOver << "\n";
        }
    }

    double uCpu[NUM_VM] = {0}, uMem[NUM_VM] = {0};
    for (int t = 0; t < NUM_TASK; t++) {
        int vm = min(NUM_VM - 1, max(0, (int)floor(gBest[t])));
        uCpu[vm] += taskCpu[t];
        uMem[vm] += taskMem[t];
    }

    cout << "\n=== Optimized VM Allocation (gBest) ===\n";
    for (int v = 0; v < NUM_VM; v++) {
        cout << "  VM_" << setw(2) << (v + 1) << ": CPU " << setw(5) << uCpu[v] << "/100 | Mem "
             << setw(5) << uMem[v] << "/128\n";
    }
    cout << "Imbalance Before: " << fixed << setprecision(4) << initImb << " (Overloads=" << initOver << ")\n";
    cout << "Imbalance After : " << gImb << " (Overloads=" << gOver << ")\n";

    return 0;
}
