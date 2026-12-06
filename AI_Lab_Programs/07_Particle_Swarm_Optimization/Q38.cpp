/*
 * Problem 38: Wireless Sensor Network Placement using PSO
 * Description:
 *   Places a fixed number of sensors (e.g., 6 sensors) with sensing radius R=5.5
 *   on a 20x20 geographical field. Each particle encodes (x1, y1, ..., xN, yN).
 *   Maximizes percentage of area covered while enforcing boundary constraints.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int FIELD = 20;
const double RADIUS = 5.5;

double rand01() { return (double)rand() / RAND_MAX; }

double calcCoverage(const vector<double>& pos, int numSensors) {
    int covered = 0;
    for (int gx = 0; gx < FIELD; gx++) {
        for (int gy = 0; gy < FIELD; gy++) {
            for (int s = 0; s < numSensors; s++) {
                double sx = pos[2 * s], sy = pos[2 * s + 1];
                double d = sqrt(pow(gx + 0.5 - sx, 2) + pow(gy + 0.5 - sy, 2));
                if (d <= RADIUS) {
                    covered++;
                    break;
                }
            }
        }
    }
    return (100.0 * covered) / (FIELD * FIELD);
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q38: Wireless Sensor Placement (PSO)\n";
    cout << "====================================================\n";
    cout << "Enter number of sensors (e.g., 6, or 1 for default 6): ";

    int numSensors;
    while (!(cin >> numSensors) || numSensors < 1 || numSensors > 15) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input (1-15): ";
    }
    if (numSensors == 1) numSensors = 6;

    const int DIM = 2 * numSensors;
    const int SWARM = 25;
    const int MAX_ITER = 60;

    vector<vector<double>> pos(SWARM, vector<double>(DIM));
    vector<vector<double>> vel(SWARM, vector<double>(DIM));
    vector<vector<double>> pBest(SWARM, vector<double>(DIM));
    vector<double> pBestCov(SWARM);
    vector<double> gBest(DIM);
    double gBestCov = -1.0;

    for (int i = 0; i < SWARM; i++) {
        for (int d = 0; d < DIM; d++) {
            pos[i][d] = rand01() * FIELD;
            vel[i][d] = (rand01() * 2.0 - 1.0) * 2.0;
            pBest[i][d] = pos[i][d];
        }
        pBestCov[i] = calcCoverage(pos[i], numSensors);
        if (pBestCov[i] > gBestCov) { gBestCov = pBestCov[i]; gBest = pos[i]; }
    }

    cout << "\nInitial gBest Coverage: " << fixed << setprecision(2) << gBestCov << "%\n\n";
    cout << "--- PSO Progress ---\n";

    for (int it = 1; it <= MAX_ITER; it++) {
        for (int i = 0; i < SWARM; i++) {
            for (int d = 0; d < DIM; d++) {
                vel[i][d] = 0.72 * vel[i][d] + 1.49 * rand01() * (pBest[i][d] - pos[i][d])
                                             + 1.49 * rand01() * (gBest[d] - pos[i][d]);
                pos[i][d] += vel[i][d];
                if (pos[i][d] < 0.0) { pos[i][d] = 0.0; vel[i][d] = 0; }
                if (pos[i][d] > FIELD) { pos[i][d] = FIELD; vel[i][d] = 0; }
            }
            double cov = calcCoverage(pos[i], numSensors);
            if (cov > pBestCov[i]) {
                pBestCov[i] = cov; pBest[i] = pos[i];
                if (cov > gBestCov) { gBestCov = cov; gBest = pos[i]; }
            }
        }
        if (it == 1 || it % 10 == 0 || it == MAX_ITER) {
            cout << "Iter " << setw(2) << it << " | gBest Coverage: " << fixed << setprecision(2) << gBestCov << "%\n";
        }
    }

    cout << "\n=== Optimal Sensor Coordinates (gBest) ===\n";
    for (int s = 0; s < numSensors; s++) {
        cout << "  Sensor " << (s + 1) << ": (" << fixed << setprecision(2)
             << gBest[2 * s] << ", " << gBest[2 * s + 1] << ")\n";
    }
    cout << "Maximum Area Coverage: " << gBestCov << "%\n";

    return 0;
}
