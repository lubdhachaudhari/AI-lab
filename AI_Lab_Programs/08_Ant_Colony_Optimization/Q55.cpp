/*
 * Problem 55: Feature Selection using Ant Colony Optimization (ACO)
 * Description:
 *   20-feature dataset (5 informative, 15 noisy). Ants construct candidate
 *   feature subsets guided by per-feature pheromone levels and class-separation
 *   heuristic scores. Updates pheromones based on classification accuracy and
 *   subset compactness, and compares all 20 features vs the selected subset.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int N_FEAT = 20;
const int N_SAMP = 40;

struct Sample {
    double x[N_FEAT];
    int label;
};

double rand01() { return (double)rand() / RAND_MAX; }

double evalSubset(const vector<int>& mask, const vector<Sample>& data, int& selCnt) {
    selCnt = 0;
    for (int f = 0; f < N_FEAT; f++) selCnt += mask[f];
    if (selCnt == 0) return 0.0;

    const int TRAIN = 24;
    double m0[N_FEAT] = {0}, m1[N_FEAT] = {0};
    int c0 = 0, c1 = 0;
    for (int i = 0; i < TRAIN; i++) {
        if (data[i].label == 0) { c0++; for (int f = 0; f < N_FEAT; f++) m0[f] += data[i].x[f]; }
        else { c1++; for (int f = 0; f < N_FEAT; f++) m1[f] += data[i].x[f]; }
    }
    for (int f = 0; f < N_FEAT; f++) { m0[f] /= c0; m1[f] /= c1; }

    int correct = 0;
    for (int i = TRAIN; i < N_SAMP; i++) {
        double d0 = 0, d1 = 0;
        for (int f = 0; f < N_FEAT; f++) {
            if (mask[f]) {
                d0 += pow(data[i].x[f] - m0[f], 2);
                d1 += pow(data[i].x[f] - m1[f], 2);
            }
        }
        if ((d0 <= d1 ? 0 : 1) == data[i].label) correct++;
    }
    return (double)correct / (N_SAMP - TRAIN);
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q55: Feature Selection using ACO (20 Features)\n";
    cout << "====================================================\n";
    cout << "Enter ACO iterations (e.g., 40, or 1 for default 40): ";

    int maxIter;
    while (!(cin >> maxIter) || maxIter < 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input: ";
    }
    if (maxIter == 1) maxIter = 40;

    vector<Sample> data(N_SAMP);
    for (int i = 0; i < N_SAMP; i++) {
        data[i].label = i % 2;
        for (int f = 0; f < N_FEAT; f++) {
            double noise = rand01() * 2.0 - 1.0;
            data[i].x[f] = (f < 5) ? ((data[i].label ? 1.5 : -1.5) + noise * 0.6) : (noise * 3.5);
        }
    }

    // Simple Fisher-like separation heuristic per feature
    double eta[N_FEAT];
    for (int f = 0; f < N_FEAT; f++) {
        double s0 = 0, s1 = 0;
        int c0 = 0, c1 = 0;
        for (int i = 0; i < 24; i++) {
            if (data[i].label == 0) { s0 += data[i].x[f]; c0++; }
            else { s1 += data[i].x[f]; c1++; }
        }
        eta[f] = fabs(s0 / c0 - s1 / c1) + 0.1;
    }

    vector<int> allMask(N_FEAT, 1);
    int dummy = 0;
    double allAcc = evalSubset(allMask, data, dummy);

    vector<double> tau(N_FEAT, 1.0);
    const int NUM_ANTS = 20;
    vector<int> bestMask = allMask;
    double bestFit = -1e9, bestAcc = 0.0;
    int bestCnt = N_FEAT;

    cout << "\nAll 20 Features Accuracy: " << fixed << setprecision(2) << (allAcc * 100.0) << "%\n\n";
    cout << "--- ACO Feature Selection Progress ---\n";

    for (int it = 1; it <= maxIter; it++) {
        vector<vector<int>> antMasks(NUM_ANTS, vector<int>(N_FEAT, 0));
        vector<double> antFits(NUM_ANTS);

        for (int k = 0; k < NUM_ANTS; k++) {
            int subsetSize = 3 + rand() % 7; // Construct subset of 3..9 features
            vector<bool> chosen(N_FEAT, false);
            for (int step = 0; step < subsetSize; step++) {
                double probs[N_FEAT] = {0}, sumP = 0.0;
                for (int f = 0; f < N_FEAT; f++) {
                    if (!chosen[f]) {
                        probs[f] = tau[f] * eta[f];
                        sumP += probs[f];
                    }
                }
                double r = rand01() * sumP, cum = 0.0;
                int pick = 0;
                for (int f = 0; f < N_FEAT; f++) {
                    if (!chosen[f]) {
                        cum += probs[f];
                        pick = f;
                        if (cum >= r) break;
                    }
                }
                chosen[pick] = true;
                antMasks[k][pick] = 1;
            }

            int cnt = 0;
            double acc = evalSubset(antMasks[k], data, cnt);
            antFits[k] = acc - 0.015 * cnt;
            if (antFits[k] > bestFit) {
                bestFit = antFits[k]; bestMask = antMasks[k]; bestAcc = acc; bestCnt = cnt;
            }
        }

        for (int f = 0; f < N_FEAT; f++) tau[f] = max(0.05, 0.65 * tau[f]);
        for (int k = 0; k < NUM_ANTS; k++) {
            double dep = max(0.01, antFits[k]);
            for (int f = 0; f < N_FEAT; f++) {
                if (antMasks[k][f]) tau[f] += dep * 0.2;
            }
        }

        if (it == 1 || it % 10 == 0 || it == maxIter) {
            cout << "Iter " << setw(2) << it << " | Best Acc: " << fixed << setprecision(2)
                 << (bestAcc * 100.0) << "% | Features: " << bestCnt
                 << " | Pheromone(F0)=" << setprecision(3) << tau[0] << "\n";
        }
    }

    cout << "\n=== Optimal Feature Subset (ACO) ===\n";
    cout << "Selected Features: ";
    for (int f = 0; f < N_FEAT; f++) if (bestMask[f]) cout << "F" << f << " ";
    cout << "\nAll Features (20) Accuracy       : " << fixed << setprecision(2) << (allAcc * 100.0) << "%\n";
    cout << "Selected Features (" << bestCnt << ") Accuracy  : " << (bestAcc * 100.0) << "%\n";

    return 0;
}
