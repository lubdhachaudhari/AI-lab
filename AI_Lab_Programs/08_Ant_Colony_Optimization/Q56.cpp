/*
 * Problem 56: Medical Image Segmentation using ACO
 * Description:
 *   Segments a sample 8x8 grayscale medical image into 3 regions using 2 optimal
 *   intensity thresholds (T1, T2).
 *   Ants probabilistically select threshold levels from candidate bins using
 *   pheromones updated via Otsu's between-class variance segmentation quality.
 *   Note: Demonstrates segmentation on a built-in 8x8 sample matrix.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <algorithm>

using namespace std;

double rand01() { return (double)rand() / RAND_MAX; }

double otsuScore(const int hist[256], int total, int t1, int t2) {
    if (t1 >= t2) return 0.0;
    double gMean = 0.0;
    for (int i = 0; i < 256; i++) gMean += i * ((double)hist[i] / total);
    int b[4] = {0, t1 + 1, t2 + 1, 256};
    double var = 0.0;
    for (int c = 0; c < 3; c++) {
        double w = 0, mu = 0;
        for (int i = b[c]; i < b[c + 1]; i++) {
            double p = (double)hist[i] / total;
            w += p; mu += i * p;
        }
        if (w > 1e-9) { mu /= w; var += w * pow(mu - gMean, 2); }
    }
    return var;
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q56: Medical Image Segmentation (ACO)\n";
    cout << "====================================================\n";
    cout << "Note: Educational 8x8 grayscale sample medical image.\n\n";
    cout << "Enter ACO iterations (e.g., 30, or 1 for default 30): ";

    int maxIter;
    while (!(cin >> maxIter) || maxIter < 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input: ";
    }
    if (maxIter == 1) maxIter = 30;

    int img[8][8] = {
        { 20,  25,  30, 110, 115, 118,  28,  22},
        { 22, 108, 115, 122, 125, 112, 105,  25},
        { 25, 114, 210, 225, 220, 120, 110,  30},
        { 28, 118, 228, 240, 232, 215, 116,  24},
        { 24, 120, 218, 235, 226, 124, 112,  26},
        { 21, 110, 116, 122, 118, 114, 108,  20},
        { 18,  26, 106, 112, 115,  29,  24,  19},
        { 22,  24,  28,  32,  25,  22,  20,  18}
    };

    int hist[256] = {0};
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            hist[img[r][c]]++;

    // Discretize threshold candidates in steps of 10: 20, 30, ..., 240 (23 bins)
    const int BINS = 23;
    int cand[BINS];
    for (int i = 0; i < BINS; i++) cand[i] = 20 + i * 10;

    double tau1[BINS], tau2[BINS];
    for (int i = 0; i < BINS; i++) { tau1[i] = 1.0; tau2[i] = 1.0; }

    int bestT1 = 60, bestT2 = 160;
    double bestScore = -1.0;
    const int NUM_ANTS = 20;

    cout << "\n--- ACO Threshold Optimization ---\n";
    for (int it = 1; it <= maxIter; it++) {
        vector<int> antB1(NUM_ANTS), antB2(NUM_ANTS);
        vector<double> antScore(NUM_ANTS);

        for (int k = 0; k < NUM_ANTS; k++) {
            double s1 = 0;
            for (int i = 0; i < BINS - 2; i++) s1 += tau1[i];
            double r1 = rand01() * s1, c1 = 0;
            int b1 = 0;
            for (int i = 0; i < BINS - 2; i++) {
                c1 += tau1[i]; b1 = i; if (c1 >= r1) break;
            }

            double s2 = 0;
            for (int i = b1 + 2; i < BINS; i++) s2 += tau2[i];
            double r2 = rand01() * s2, c2 = 0;
            int b2 = b1 + 2;
            for (int i = b1 + 2; i < BINS; i++) {
                c2 += tau2[i]; b2 = i; if (c2 >= r2) break;
            }

            antB1[k] = b1; antB2[k] = b2;
            antScore[k] = otsuScore(hist, 64, cand[b1], cand[b2]);
            if (antScore[k] > bestScore) {
                bestScore = antScore[k];
                bestT1 = cand[b1];
                bestT2 = cand[b2];
            }
        }

        for (int i = 0; i < BINS; i++) {
            tau1[i] = max(0.05, 0.65 * tau1[i]);
            tau2[i] = max(0.05, 0.65 * tau2[i]);
        }
        for (int k = 0; k < NUM_ANTS; k++) {
            double dep = antScore[k] / 2000.0;
            tau1[antB1[k]] += dep;
            tau2[antB2[k]] += dep;
        }

        if (it == 1 || it % 10 == 0 || it == maxIter) {
            cout << "Iter " << setw(2) << it << " | Best T1=" << bestT1 << ", T2=" << bestT2
                 << " | Otsu Quality=" << fixed << setprecision(2) << bestScore << "\n";
        }
    }

    cout << "\nOriginal Image:\n";
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) cout << setw(4) << img[r][c];
        cout << "\n";
    }
    cout << "\nSegmented Image ('.' <= " << bestT1 << ", '+' <= " << bestT2 << ", '#' > " << bestT2 << "):\n";
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            if (img[r][c] <= bestT1) cout << "  . ";
            else if (img[r][c] <= bestT2) cout << "  + ";
            else cout << "  # ";
        }
        cout << "\n";
    }
    cout << "\nOptimal ACO Thresholds: T1 = " << bestT1 << ", T2 = " << bestT2 << "\n";

    return 0;
}
