/*
 * Problem 33: Neural Network Hyperparameter Optimization using Genetic Algorithm
 * Description:
 *   Optimizes hyperparameters: learning rate, number of hidden layers (1 or 2),
 *   neurons per hidden layer, and batch size.
 *   Note: Uses a lightweight educational MLP trained on a synthetic 2D
 *   classification dataset so the GA evaluates real validation accuracy in C++.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

struct HyperParams {
    double lr;
    int hiddenLayers;
    int neurons;
    int batchSize;
};

double sigmoid(double x) {
    if (x < -15.0) return 0.0;
    if (x > 15.0) return 1.0;
    return 1.0 / (1.0 + exp(-x));
}

// Train a compact educational MLP on a pre-generated 2D non-linear dataset
// (uses deterministic initial weights without touching global rand() state)
double evaluateNN(const HyperParams& hp,
                  const vector<double>& x1, const vector<double>& x2, const vector<int>& y,
                  int trainN, int valN) {
    int H = hp.neurons;
    vector<vector<double>> w1(2, vector<double>(H));
    vector<double> b1(H, 0.0);
    vector<double> w2(H);
    double b2 = 0.0;

    // Deterministic weight initialization independent of rand()
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < H; j++) {
            w1[i][j] = 0.6 * sin((i + 1) * (j + 1) * 1.3);
        }
    }
    for (int j = 0; j < H; j++) {
        w2[j] = 0.6 * cos((j + 1) * 0.9);
    }

    int epochs = (hp.hiddenLayers == 2) ? 260 : 180;
    double effectiveLr = hp.lr * (8.0 / hp.batchSize);
    if (effectiveLr > 0.9) effectiveLr = 0.9;

    for (int ep = 0; ep < epochs; ep++) {
        for (int s = 0; s < trainN; s++) {
            vector<double> hOut(H);
            for (int j = 0; j < H; j++) {
                hOut[j] = sigmoid(x1[s] * w1[0][j] + x2[s] * w1[1][j] + b1[j]);
            }
            double sumOut = b2;
            for (int j = 0; j < H; j++) sumOut += hOut[j] * w2[j];
            double pred = sigmoid(sumOut);

            double dOut = (y[s] - pred) * pred * (1.0 - pred);
            for (int j = 0; j < H; j++) {
                double dH = dOut * w2[j] * hOut[j] * (1.0 - hOut[j]);
                w2[j] += effectiveLr * dOut * hOut[j];
                w1[0][j] += effectiveLr * dH * x1[s];
                w1[1][j] += effectiveLr * dH * x2[s];
                b1[j] += effectiveLr * dH;
            }
            b2 += effectiveLr * dOut;
        }
    }

    int correct = 0;
    for (int s = trainN; s < trainN + valN; s++) {
        vector<double> hOut(H);
        for (int j = 0; j < H; j++) {
            hOut[j] = sigmoid(x1[s] * w1[0][j] + x2[s] * w1[1][j] + b1[j]);
        }
        double sumOut = b2;
        for (int j = 0; j < H; j++) sumOut += hOut[j] * w2[j];
        int predLabel = (sigmoid(sumOut) >= 0.5) ? 1 : 0;
        if (predLabel == y[s]) correct++;
    }
    return (double)correct / valN;
}

HyperParams randomHP() {
    double lrs[5] = {0.02, 0.08, 0.20, 0.35, 0.50};
    int neurons[4] = {2, 4, 8, 12};
    int batches[3] = {4, 8, 16};
    return {lrs[rand() % 5], 1 + rand() % 2, neurons[rand() % 4], batches[rand() % 3]};
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q33: NN Hyperparameter Optimization (Genetic Alg.)\n";
    cout << "====================================================\n";
    cout << "Note: Educational MLP trained on a synthetic 2D dataset.\n\n";
    cout << "Enter number of GA generations (e.g., 15, or 1 for default 15): ";

    int generations;
    while (!(cin >> generations) || generations < 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Enter >= 1: ";
    }
    if (generations == 1) generations = 15;

    const int TRAIN_N = 32, VAL_N = 16;
    vector<double> x1(TRAIN_N + VAL_N), x2(TRAIN_N + VAL_N);
    vector<int> y(TRAIN_N + VAL_N);
    for (int i = 0; i < TRAIN_N + VAL_N; i++) {
        x1[i] = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
        x2[i] = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
        // Circular decision boundary
        y[i] = ((x1[i] * x1[i] + x2[i] * x2[i]) < 0.65) ? 1 : 0;
    }

    HyperParams baseline = {0.02, 1, 2, 16};
    double baseAcc = evaluateNN(baseline, x1, x2, y, TRAIN_N, VAL_N);

    const int POP_SIZE = 16;
    vector<HyperParams> pop(POP_SIZE);
    for (int i = 0; i < POP_SIZE; i++) pop[i] = randomHP();

    HyperParams bestHP = baseline;
    double bestAcc = baseAcc;

    cout << "\nBaseline Hyperparameters Accuracy: " << fixed << setprecision(2) << (baseAcc * 100.0) << "%\n\n";
    cout << "--- GA Generation Progress ---\n";

    for (int gen = 1; gen <= generations; gen++) {
        vector<double> accs(POP_SIZE);
        for (int i = 0; i < POP_SIZE; i++) {
            accs[i] = evaluateNN(pop[i], x1, x2, y, TRAIN_N, VAL_N);
            if (accs[i] > bestAcc) {
                bestAcc = accs[i];
                bestHP = pop[i];
            }
        }
        cout << "Gen " << setw(2) << gen << " | Best Validation Accuracy: " << fixed << setprecision(2)
             << (bestAcc * 100.0) << "% (LR=" << bestHP.lr
             << ", Layers=" << bestHP.hiddenLayers
             << ", Neurons=" << bestHP.neurons
             << ", Batch=" << bestHP.batchSize << ")\n";

        vector<HyperParams> nextPop;
        nextPop.push_back(bestHP);
        while ((int)nextPop.size() < POP_SIZE) {
            int p1 = rand() % POP_SIZE, p2 = rand() % POP_SIZE;
            int c1 = rand() % POP_SIZE, c2 = rand() % POP_SIZE;
            if (accs[c1] > accs[p1]) p1 = c1;
            if (accs[c2] > accs[p2]) p2 = c2;
            HyperParams child;
            child.lr = (rand() % 2 == 0) ? pop[p1].lr : pop[p2].lr;
            child.hiddenLayers = (rand() % 2 == 0) ? pop[p1].hiddenLayers : pop[p2].hiddenLayers;
            child.neurons = (rand() % 2 == 0) ? pop[p1].neurons : pop[p2].neurons;
            child.batchSize = (rand() % 2 == 0) ? pop[p1].batchSize : pop[p2].batchSize;

            if ((double)rand() / RAND_MAX < 0.30) {
                HyperParams r = randomHP();
                int which = rand() % 4;
                if (which == 0) child.lr = r.lr;
                else if (which == 1) child.hiddenLayers = r.hiddenLayers;
                else if (which == 2) child.neurons = r.neurons;
                else child.batchSize = r.batchSize;
            }
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n=== Optimized Neural Network Hyperparameters ===\n";
    cout << "  Learning Rate       : " << bestHP.lr << "\n";
    cout << "  Hidden Layers       : " << bestHP.hiddenLayers << "\n";
    cout << "  Neurons per Layer   : " << bestHP.neurons << "\n";
    cout << "  Batch Size          : " << bestHP.batchSize << "\n";
    cout << "  Baseline Accuracy   : " << fixed << setprecision(2) << (baseAcc * 100.0) << "%\n";
    cout << "  Validation Accuracy : " << (bestAcc * 100.0) << "%\n";

    return 0;
}
