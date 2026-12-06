/*
 * Problem 44: Feature Selection using Binary Particle Swarm Optimization (BPSO)
 * Description:
 *   20-feature dataset (5 informative + 15 noisy features).
 *   Each particle is a binary vector of length 20 (1=selected, 0=excluded).
 *   Implements Binary PSO using sigmoid velocity transfer function:
 *     S(v) = 1 / (1 + exp(-v)), x = 1 if rand() < S(v) else 0.
 *   Compares accuracy using all 20 features vs BPSO-selected subset.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int N_FEAT = 20;
const int N_SAMPLES = 40;

struct Sample {
    double x[N_FEAT];
    int label;
};

double rand01() { return (double)rand() / RAND_MAX; }

double evalFeatures(const vector<int>& mask, const vector<Sample>& data, int& selCount) {
    selCount = 0;
    for (int f = 0; f < N_FEAT; f++) selCount += mask[f];
    if (selCount == 0) return 0.0;

    const int TRAIN = 24;
    double m0[N_FEAT] = {0}, m1[N_FEAT] = {0};
    int c0 = 0, c1 = 0;
    for (int i = 0; i < TRAIN; i++) {
        if (data[i].label == 0) { c0++; for (int f = 0; f < N_FEAT; f++) m0[f] += data[i].x[f]; }
        else { c1++; for (int f = 0; f < N_FEAT; f++) m1[f] += data[i].x[f]; }
    }
    for (int f = 0; f < N_FEAT; f++) { m0[f] /= c0; m1[f] /= c1; }

    int correct = 0;
    for (int i = TRAIN; i < N_SAMPLES; i++) {
        double d0 = 0, d1 = 0;
        for (int f = 0; f < N_FEAT; f++) {
            if (mask[f]) {
                d0 += pow(data[i].x[f] - m0[f], 2);
                d1 += pow(data[i].x[f] - m1[f], 2);
            }
        }
        if ((d0 <= d1 ? 0 : 1) == data[i].label) correct++;
    }
    return (double)correct / (N_SAMPLES - TRAIN);
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q44: Feature Selection using Binary PSO (20 Feats)\n";
    cout << "====================================================\n";
    cout << "Enter Binary PSO iterations (e.g., 50, or 1 for default 50): ";

    int maxIter;
    while (!(cin >> maxIter) || maxIter < 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input: ";
    }
    if (maxIter == 1) maxIter = 50;

    vector<Sample> data(N_SAMPLES);
    for (int i = 0; i < N_SAMPLES; i++) {
        data[i].label = i % 2;
        for (int f = 0; f < N_FEAT; f++) {
            double noise = rand01() * 2.0 - 1.0;
            data[i].x[f] = (f < 5) ? ((data[i].label ? 1.5 : -1.5) + noise * 0.6) : (noise * 3.5);
        }
    }

    vector<int> allMask(N_FEAT, 1);
    int dummy = 0;
    double allAcc = evalFeatures(allMask, data, dummy);

    const int SWARM = 30;
    vector<vector<int>> pos(SWARM, vector<int>(N_FEAT));
    vector<vector<double>> vel(SWARM, vector<double>(N_FEAT));
    vector<vector<int>> pBest(SWARM, vector<int>(N_FEAT));
    vector<double> pBestFit(SWARM);
    vector<int> gBest(N_FEAT);
    double gBestFit = -1e9, gBestAcc = 0.0;
    int gBestCnt = N_FEAT;

    for (int i = 0; i < SWARM; i++) {
        for (int f = 0; f < N_FEAT; f++) {
            pos[i][f] = rand() % 2;
            vel[i][f] = (rand01() * 2.0 - 1.0) * 2.0;
            pBest[i][f] = pos[i][f];
        }
        int cnt = 0;
        double acc = evalFeatures(pos[i], data, cnt);
        pBestFit[i] = acc - 0.015 * cnt;
        if (pBestFit[i] > gBestFit) {
            gBestFit = pBestFit[i]; gBest = pos[i]; gBestAcc = acc; gBestCnt = cnt;
        }
    }

    cout << "\nAll 20 Features Accuracy: " << fixed << setprecision(2) << (allAcc * 100.0) << "%\n\n";
    cout << "--- Binary PSO Progress ---\n";

    for (int it = 1; it <= maxIter; it++) {
        for (int i = 0; i < SWARM; i++) {
            for (int f = 0; f < N_FEAT; f++) {
                vel[i][f] = 0.7 * vel[i][f] + 1.5 * rand01() * (pBest[i][f] - pos[i][f])
                                            + 1.5 * rand01() * (gBest[f] - pos[i][f]);
                if (vel[i][f] > 4.0) vel[i][f] = 4.0;
                if (vel[i][f] < -4.0) vel[i][f] = -4.0;
                double sig = 1.0 / (1.0 + exp(-vel[i][f]));
                pos[i][f] = (rand01() < sig) ? 1 : 0;
            }
            int cnt = 0;
            double acc = evalFeatures(pos[i], data, cnt);
            double fit = acc - 0.015 * cnt;
            if (fit > pBestFit[i]) {
                pBestFit[i] = fit; pBest[i] = pos[i];
                if (fit > gBestFit) {
                    gBestFit = fit; gBest = pos[i]; gBestAcc = acc; gBestCnt = cnt;
                }
            }
        }
        if (it == 1 || it % 10 == 0 || it == maxIter) {
            cout << "Iter " << setw(2) << it << " | gBest Acc: " << fixed << setprecision(2)
                 << (gBestAcc * 100.0) << "% | Selected Features: " << gBestCnt << "\n";
        }
    }

    cout << "\n=== Optimal Feature Subset (Binary PSO gBest) ===\n";
    cout << "Binary Vector: ";
    for (int f = 0; f < N_FEAT; f++) cout << gBest[f];
    cout << "\nSelected Indices: ";
    for (int f = 0; f < N_FEAT; f++) if (gBest[f]) cout << "F" << f << " ";
    cout << "\nAll Features (20) Accuracy       : " << fixed << setprecision(2) << (allAcc * 100.0) << "%\n";
    cout << "Selected Features (" << gBestCnt << ") Accuracy  : " << (gBestAcc * 100.0) << "%\n";

    return 0;
}
