/*
 * Problem 46: Medical Image Segmentation using PSO (Multi-level Otsu Thresholding)
 * Description:
 *   Segments a sample 8x8 grayscale medical image (pixel intensities 0..255)
 *   into 3 intensity regions using 2 optimal thresholds (T1, T2).
 *   Fitness uses Otsu's between-class variance objective.
 *   Note: Demonstrates image segmentation on a built-in educational 8x8 sample
 *   matrix without external image libraries.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <algorithm>

using namespace std;

double rand01() { return (double)rand() / RAND_MAX; }

// Multi-level Otsu's between-class variance for 2 thresholds (3 classes)
double otsuVariance(const int hist[256], int totalPixels, int t1, int t2) {
    if (t1 > t2) swap(t1, t2);
    if (t1 < 1 || t2 >= 255 || t2 - t1 < 2) return 0.0;

    double globalMean = 0.0;
    for (int i = 0; i < 256; i++) globalMean += i * ((double)hist[i] / totalPixels);

    int bounds[4] = {0, t1 + 1, t2 + 1, 256};
    double variance = 0.0;

    for (int c = 0; c < 3; c++) {
        double w = 0.0, mu = 0.0;
        for (int i = bounds[c]; i < bounds[c + 1]; i++) {
            double p = (double)hist[i] / totalPixels;
            w += p;
            mu += i * p;
        }
        if (w > 1e-9) {
            mu /= w;
            variance += w * pow(mu - globalMean, 2);
        }
    }
    return variance;
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q46: Medical Image Segmentation (PSO + Otsu)\n";
    cout << "====================================================\n";
    cout << "Note: Educational 8x8 grayscale sample medical image.\n\n";
    cout << "Enter PSO iterations (e.g., 40, or 1 for default 40): ";

    int maxIter;
    while (!(cin >> maxIter) || maxIter < 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input: ";
    }
    if (maxIter == 1) maxIter = 40;

    // 8x8 sample image: Background (~25), Soft Tissue (~115), Dense Lesion/Bone (~220)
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

    const int SWARM = 25;
    vector<vector<double>> pos(SWARM, vector<double>(2));
    vector<vector<double>> vel(SWARM, vector<double>(2));
    vector<vector<double>> pBest(SWARM, vector<double>(2));
    vector<double> pBestVal(SWARM);
    vector<double> gBest(2);
    double gBestVal = -1.0;

    for (int i = 0; i < SWARM; i++) {
        pos[i][0] = 20 + rand01() * 100;
        pos[i][1] = 130 + rand01() * 100;
        vel[i][0] = (rand01() * 2.0 - 1.0) * 10.0;
        vel[i][1] = (rand01() * 2.0 - 1.0) * 10.0;
        pBest[i] = pos[i];
        pBestVal[i] = otsuVariance(hist, 64, (int)round(pos[i][0]), (int)round(pos[i][1]));
        if (pBestVal[i] > gBestVal) { gBestVal = pBestVal[i]; gBest = pos[i]; }
    }

    cout << "\n--- PSO Threshold Search ---\n";
    for (int it = 1; it <= maxIter; it++) {
        for (int i = 0; i < SWARM; i++) {
            for (int d = 0; d < 2; d++) {
                vel[i][d] = 0.7 * vel[i][d] + 1.5 * rand01() * (pBest[i][d] - pos[i][d])
                                            + 1.5 * rand01() * (gBest[d] - pos[i][d]);
                pos[i][d] += vel[i][d];
                if (pos[i][d] < 1) pos[i][d] = 1;
                if (pos[i][d] > 254) pos[i][d] = 254;
            }
            double val = otsuVariance(hist, 64, (int)round(pos[i][0]), (int)round(pos[i][1]));
            if (val > pBestVal[i]) {
                pBestVal[i] = val; pBest[i] = pos[i];
                if (val > gBestVal) { gBestVal = val; gBest = pos[i]; }
            }
        }
        if (it == 1 || it % 10 == 0 || it == maxIter) {
            int t1 = min((int)round(gBest[0]), (int)round(gBest[1]));
            int t2 = max((int)round(gBest[0]), (int)round(gBest[1]));
            cout << "Iter " << setw(2) << it << " | T1=" << t1 << ", T2=" << t2
                 << " | Otsu Variance=" << fixed << setprecision(2) << gBestVal << "\n";
        }
    }

    int T1 = min((int)round(gBest[0]), (int)round(gBest[1]));
    int T2 = max((int)round(gBest[0]), (int)round(gBest[1]));

    cout << "\nOriginal 8x8 Pixel Intensity Matrix:\n";
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) cout << setw(4) << img[r][c];
        cout << "\n";
    }

    cout << "\nSegmented Image (Regions: '.' Background <= " << T1
         << ", '+' Tissue <= " << T2 << ", '#' Dense > " << T2 << "):\n";
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            if (img[r][c] <= T1) cout << "  . ";
            else if (img[r][c] <= T2) cout << "  + ";
            else cout << "  # ";
        }
        cout << "\n";
    }
    cout << "\nOptimal Thresholds: T1 = " << T1 << ", T2 = " << T2
         << " (Otsu Variance = " << fixed << setprecision(2) << gBestVal << ")\n";

    return 0;
}
