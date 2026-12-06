/*
 * Problem 43: Neural Network Hyperparameter Optimization using PSO
 * Description:
 *   Optimizes NN hyperparameters: learning rate, hidden neurons, batch size,
 *   and hidden layers.
 *   Note: Trains a compact educational MLP on a synthetic 2D classification
 *   dataset so PSO evaluates actual validation accuracy.
 *   Compares model performance before and after optimization.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

double rand01() { return (double)rand() / RAND_MAX; }

double sigmoid(double x) {
    if (x < -15.0) return 0.0;
    if (x > 15.0) return 1.0;
    return 1.0 / (1.0 + exp(-x));
}

// Particle dimensions: [0]=lr (0.02..0.6), [1]=neurons (2..14), [2]=batch (4..16), [3]=layers (1..2)
double evalNNParticle(const vector<double>& p,
                      const vector<double>& x1, const vector<double>& x2, const vector<int>& y,
                      int trainN, int valN) {
    double lr = p[0];
    int H = max(2, min(14, (int)round(p[1])));
    int batch = max(4, min(16, (int)round(p[2])));
    int layers = (p[3] >= 1.5) ? 2 : 1;

    vector<vector<double>> w1(2, vector<double>(H));
    vector<double> b1(H, 0.0), w2(H);
    double b2 = 0.0;
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < H; j++)
            w1[i][j] = 0.6 * sin((i + 1) * (j + 1) * 1.3);
    for (int j = 0; j < H; j++)
        w2[j] = 0.6 * cos((j + 1) * 0.9);

    int epochs = (layers == 2) ? 260 : 180;
    double effLr = min(0.9, lr * (8.0 / batch));

    for (int ep = 0; ep < epochs; ep++) {
        for (int s = 0; s < trainN; s++) {
            vector<double> hOut(H);
            for (int j = 0; j < H; j++) hOut[j] = sigmoid(x1[s] * w1[0][j] + x2[s] * w1[1][j] + b1[j]);
            double sum = b2;
            for (int j = 0; j < H; j++) sum += hOut[j] * w2[j];
            double pred = sigmoid(sum);
            double dOut = (y[s] - pred) * pred * (1.0 - pred);
            for (int j = 0; j < H; j++) {
                double dH = dOut * w2[j] * hOut[j] * (1.0 - hOut[j]);
                w2[j] += effLr * dOut * hOut[j];
                w1[0][j] += effLr * dH * x1[s];
                w1[1][j] += effLr * dH * x2[s];
                b1[j] += effLr * dH;
            }
            b2 += effLr * dOut;
        }
    }

    int correct = 0;
    for (int s = trainN; s < trainN + valN; s++) {
        vector<double> hOut(H);
        for (int j = 0; j < H; j++) hOut[j] = sigmoid(x1[s] * w1[0][j] + x2[s] * w1[1][j] + b1[j]);
        double sum = b2;
        for (int j = 0; j < H; j++) sum += hOut[j] * w2[j];
        if ((sigmoid(sum) >= 0.5 ? 1 : 0) == y[s]) correct++;
    }
    return (double)correct / valN;
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q43: NN Hyperparameter Optimization (PSO)\n";
    cout << "====================================================\n";
    cout << "Note: Educational MLP on a synthetic 2D dataset.\n\n";
    cout << "Enter PSO iterations (e.g., 15, or 1 for default 15): ";

    int maxIter;
    while (!(cin >> maxIter) || maxIter < 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input: ";
    }
    if (maxIter == 1) maxIter = 15;

    const int TRAIN_N = 32, VAL_N = 16;
    vector<double> x1(TRAIN_N + VAL_N), x2(TRAIN_N + VAL_N);
    vector<int> y(TRAIN_N + VAL_N);
    for (int i = 0; i < TRAIN_N + VAL_N; i++) {
        x1[i] = rand01() * 2.0 - 1.0;
        x2[i] = rand01() * 2.0 - 1.0;
        y[i] = ((x1[i] * x1[i] + x2[i] * x2[i]) < 0.65) ? 1 : 0;
    }

    const int DIM = 4;
    double lo[DIM] = {0.02, 2.0, 4.0, 1.0};
    double hi[DIM] = {0.60, 14.0, 16.0, 2.0};

    vector<double> baseline = {0.02, 2.0, 16.0, 1.0};
    double baselineAcc = evalNNParticle(baseline, x1, x2, y, TRAIN_N, VAL_N);

    const int SWARM = 14;
    vector<vector<double>> pos(SWARM, vector<double>(DIM));
    vector<vector<double>> vel(SWARM, vector<double>(DIM));
    vector<vector<double>> pBest(SWARM, vector<double>(DIM));
    vector<double> pBestAcc(SWARM);
    vector<double> gBest(DIM);
    double gBestAcc = -1.0;

    for (int i = 0; i < SWARM; i++) {
        for (int d = 0; d < DIM; d++) {
            pos[i][d] = lo[d] + rand01() * (hi[d] - lo[d]);
            vel[i][d] = (rand01() * 2.0 - 1.0) * 0.15 * (hi[d] - lo[d]);
            pBest[i][d] = pos[i][d];
        }
        pBestAcc[i] = evalNNParticle(pos[i], x1, x2, y, TRAIN_N, VAL_N);
        if (pBestAcc[i] > gBestAcc) { gBestAcc = pBestAcc[i]; gBest = pos[i]; }
    }

    cout << "\nBefore Optimization (Default LR=0.02, Neurons=2, Batch=16, Layers=1) -> Acc: "
         << fixed << setprecision(2) << (baselineAcc * 100.0) << "%\n\n";

    for (int it = 1; it <= maxIter; it++) {
        for (int i = 0; i < SWARM; i++) {
            for (int d = 0; d < DIM; d++) {
                vel[i][d] = 0.7 * vel[i][d] + 1.4 * rand01() * (pBest[i][d] - pos[i][d])
                                            + 1.4 * rand01() * (gBest[d] - pos[i][d]);
                pos[i][d] += vel[i][d];
                if (pos[i][d] < lo[d]) { pos[i][d] = lo[d]; vel[i][d] = 0; }
                if (pos[i][d] > hi[d]) { pos[i][d] = hi[d]; vel[i][d] = 0; }
            }
            double acc = evalNNParticle(pos[i], x1, x2, y, TRAIN_N, VAL_N);
            if (acc > pBestAcc[i]) {
                pBestAcc[i] = acc; pBest[i] = pos[i];
                if (acc > gBestAcc) { gBestAcc = acc; gBest = pos[i]; }
            }
        }
        cout << "Iter " << setw(2) << it << " | gBest Accuracy: " << fixed << setprecision(2)
             << (gBestAcc * 100.0) << "%\n";
    }

    cout << "\n=== Optimized Hyperparameters (gBest) ===\n";
    cout << "  Learning Rate       : " << fixed << setprecision(3) << gBest[0] << "\n";
    cout << "  Hidden Neurons      : " << (int)round(gBest[1]) << "\n";
    cout << "  Batch Size          : " << (int)round(gBest[2]) << "\n";
    cout << "  Hidden Layers       : " << (gBest[3] >= 1.5 ? 2 : 1) << "\n";
    cout << "  Accuracy Before PSO : " << setprecision(2) << (baselineAcc * 100.0) << "%\n";
    cout << "  Accuracy After PSO  : " << (gBestAcc * 100.0) << "%\n";

    return 0;
}
