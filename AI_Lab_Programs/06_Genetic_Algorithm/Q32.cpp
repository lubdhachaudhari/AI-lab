/*
 * Problem 32: Feature Selection using Genetic Algorithm
 * Description:
 *   Dataset with 20 features (some informative, some irrelevant/redundant).
 *   Chromosome: binary vector of length 20 (1 = selected, 0 = excluded).
 *   Evaluates classification accuracy using a Nearest-Centroid classifier on a
 *   built-in 40-sample educational dataset, balancing accuracy and feature count.
 *   Compares performance using all 20 features vs the GA-selected subset.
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

// Simple Nearest-Centroid Accuracy Evaluation (Leave-One-Out style or Train/Test split)
double evaluateSubset(const vector<int>& mask, const vector<Sample>& data, int& selectedCount) {
    selectedCount = 0;
    for (int f = 0; f < N_FEAT; f++) selectedCount += mask[f];
    if (selectedCount == 0) return 0.0;

    // Split: first 24 samples train, last 16 samples test
    const int TRAIN = 24;
    double mean0[N_FEAT] = {0}, mean1[N_FEAT] = {0};
    int c0 = 0, c1 = 0;

    for (int i = 0; i < TRAIN; i++) {
        if (data[i].label == 0) {
            c0++;
            for (int f = 0; f < N_FEAT; f++) mean0[f] += data[i].x[f];
        } else {
            c1++;
            for (int f = 0; f < N_FEAT; f++) mean1[f] += data[i].x[f];
        }
    }
    for (int f = 0; f < N_FEAT; f++) {
        if (c0 > 0) mean0[f] /= c0;
        if (c1 > 0) mean1[f] /= c1;
    }

    int correct = 0;
    for (int i = TRAIN; i < N_SAMPLES; i++) {
        double d0 = 0.0, d1 = 0.0;
        for (int f = 0; f < N_FEAT; f++) {
            if (mask[f]) {
                d0 += pow(data[i].x[f] - mean0[f], 2);
                d1 += pow(data[i].x[f] - mean1[f], 2);
            }
        }
        int pred = (d0 <= d1) ? 0 : 1;
        if (pred == data[i].label) correct++;
    }
    return (double)correct / (N_SAMPLES - TRAIN);
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q32: Feature Selection (20 Features - Genetic Alg.)\n";
    cout << "====================================================\n";
    cout << "Note: Uses a synthetic 40-sample, 20-feature educational dataset\n"
         << "with Nearest-Centroid classification.\n\n";

    cout << "Enter number of GA generations (e.g., 60, or 1 for default 60): ";
    int generations;
    while (!(cin >> generations) || generations < 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Enter >= 1: ";
    }
    if (generations == 1) generations = 60;

    // Generate synthetic dataset: Features 0..4 are informative, 5..19 are noisy/irrelevant
    vector<Sample> data(N_SAMPLES);
    for (int i = 0; i < N_SAMPLES; i++) {
        data[i].label = (i % 2);
        for (int f = 0; f < N_FEAT; f++) {
            double noise = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
            if (f < 5) {
                data[i].x[f] = (data[i].label == 1 ? 1.5 : -1.5) + noise * 0.6;
            } else {
                data[i].x[f] = noise * 3.5; // High-variance irrelevant feature
            }
        }
    }

    vector<int> allMask(N_FEAT, 1);
    int dummyCount = 0;
    double allAcc = evaluateSubset(allMask, data, dummyCount);

    const int POP_SIZE = 50;
    vector<vector<int>> pop(POP_SIZE, vector<int>(N_FEAT));
    for (int i = 0; i < POP_SIZE; i++) {
        for (int f = 0; f < N_FEAT; f++) pop[i][f] = rand() % 2;
    }

    vector<int> bestMask = allMask;
    double bestFit = -1.0, bestAcc = 0.0;
    int bestCount = N_FEAT;

    cout << "\nBaseline (All 20 Features) Accuracy: " << fixed << setprecision(2) << (allAcc * 100.0) << "%\n\n";
    cout << "--- GA Generation Progress ---\n";

    for (int gen = 1; gen <= generations; gen++) {
        vector<double> fit(POP_SIZE);
        for (int i = 0; i < POP_SIZE; i++) {
            int cnt = 0;
            double acc = evaluateSubset(pop[i], data, cnt);
            fit[i] = acc - 0.015 * cnt; // Reward accuracy, penalize excess features
            if (fit[i] > bestFit) {
                bestFit = fit[i];
                bestMask = pop[i];
                bestAcc = acc;
                bestCount = cnt;
            }
        }

        if (gen == 1 || gen % 15 == 0 || gen == generations) {
            cout << "Gen " << setw(3) << gen << " | Best Acc: " << fixed << setprecision(2)
                 << (bestAcc * 100.0) << "% | Features: " << bestCount
                 << " | Fitness: " << setprecision(4) << bestFit << "\n";
        }

        vector<vector<int>> nextPop;
        nextPop.push_back(bestMask);
        while ((int)nextPop.size() < POP_SIZE) {
            int p1 = rand() % POP_SIZE, p2 = rand() % POP_SIZE;
            for (int k = 0; k < 2; k++) {
                int c1 = rand() % POP_SIZE, c2 = rand() % POP_SIZE;
                if (fit[c1] > fit[p1]) p1 = c1;
                if (fit[c2] > fit[p2]) p2 = c2;
            }
            int cut = rand() % N_FEAT;
            vector<int> child(N_FEAT);
            for (int f = 0; f < N_FEAT; f++) {
                child[f] = (f < cut) ? pop[p1][f] : pop[p2][f];
                if ((double)rand() / RAND_MAX < 0.08) child[f] = 1 - child[f];
            }
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n=== Optimal Feature Subset ===\n";
    cout << "Binary Chromosome: ";
    for (int f = 0; f < N_FEAT; f++) cout << bestMask[f];
    cout << "\nSelected Feature Indices: ";
    for (int f = 0; f < N_FEAT; f++) {
        if (bestMask[f]) cout << "F" << f << " ";
    }
    cout << "\nAll Features (20) Accuracy      : " << fixed << setprecision(2) << (allAcc * 100.0) << "%\n";
    cout << "Selected Features (" << bestCount << ") Accuracy : " << (bestAcc * 100.0) << "%\n";

    return 0;
}
