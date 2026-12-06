/*
 * Problem 34: Wireless Sensor Network Placement using Genetic Algorithm
 * Description:
 *   Places up to N sensors on a 20x20 geographical grid. Each sensor has a fixed
 *   sensing radius R and an active on/off bit.
 *   Fitness maximizes coverage percentage while minimizing active sensor count
 *   and overlapping coverage regions.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int GRID_SIZE = 20;
const int MAX_SENSORS = 8;
const double RADIUS = 5.5;

struct SensorGene {
    double x, y;
    int active;
};

double evaluateWSN(const vector<SensorGene>& chrom, double& covPct, int& activeCnt, int& overlapCells) {
    activeCnt = 0;
    for (int s = 0; s < MAX_SENSORS; s++) activeCnt += chrom[s].active;

    int covered = 0;
    overlapCells = 0;

    for (int gx = 0; gx < GRID_SIZE; gx++) {
        for (int gy = 0; gy < GRID_SIZE; gy++) {
            int hits = 0;
            for (int s = 0; s < MAX_SENSORS; s++) {
                if (!chrom[s].active) continue;
                double d = sqrt(pow(gx + 0.5 - chrom[s].x, 2) + pow(gy + 0.5 - chrom[s].y, 2));
                if (d <= RADIUS) hits++;
            }
            if (hits >= 1) covered++;
            if (hits > 1) overlapCells += (hits - 1);
        }
    }

    covPct = (100.0 * covered) / (GRID_SIZE * GRID_SIZE);
    return covPct - activeCnt * 2.0 - overlapCells * 0.08;
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q34: Wireless Sensor Placement (Genetic Algorithm)\n";
    cout << "====================================================\n";
    cout << "Enter number of GA generations (e.g., 80, or 1 for default 80): ";

    int generations;
    while (!(cin >> generations) || generations < 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input: ";
    }
    if (generations == 1) generations = 80;

    const int POP_SIZE = 50;
    vector<vector<SensorGene>> pop(POP_SIZE, vector<SensorGene>(MAX_SENSORS));
    for (int i = 0; i < POP_SIZE; i++) {
        for (int s = 0; s < MAX_SENSORS; s++) {
            pop[i][s] = {
                ((double)rand() / RAND_MAX) * GRID_SIZE,
                ((double)rand() / RAND_MAX) * GRID_SIZE,
                1
            };
        }
    }

    double initCov = 0; int initAct = 0, initOv = 0;
    vector<SensorGene> bestChrom = pop[0];
    double bestFit = evaluateWSN(pop[0], initCov, initAct, initOv);
    double bestCov = initCov;
    int bestAct = initAct, bestOv = initOv;

    cout << "\nInitial Placement -> Coverage: " << fixed << setprecision(2) << initCov
         << "% | Active Sensors: " << initAct << " | Overlap Cells: " << initOv << "\n\n";
    cout << "--- GA Generation Progress ---\n";

    for (int gen = 1; gen <= generations; gen++) {
        vector<double> fit(POP_SIZE);
        for (int i = 0; i < POP_SIZE; i++) {
            double cov = 0; int act = 0, ov = 0;
            fit[i] = evaluateWSN(pop[i], cov, act, ov);
            if (fit[i] > bestFit) {
                bestFit = fit[i]; bestChrom = pop[i];
                bestCov = cov; bestAct = act; bestOv = ov;
            }
        }
        if (gen == 1 || gen % 20 == 0 || gen == generations) {
            cout << "Gen " << setw(3) << gen << " | Coverage: " << fixed << setprecision(2) << bestCov
                 << "% | Active: " << bestAct << " | Overlap: " << bestOv
                 << " | Fitness: " << bestFit << "\n";
        }

        vector<vector<SensorGene>> nextPop;
        nextPop.push_back(bestChrom);
        while ((int)nextPop.size() < POP_SIZE) {
            int p1 = rand() % POP_SIZE, p2 = rand() % POP_SIZE;
            for (int k = 0; k < 2; k++) {
                int c1 = rand() % POP_SIZE, c2 = rand() % POP_SIZE;
                if (fit[c1] > fit[p1]) p1 = c1;
                if (fit[c2] > fit[p2]) p2 = c2;
            }
            vector<SensorGene> child(MAX_SENSORS);
            for (int s = 0; s < MAX_SENSORS; s++) {
                child[s] = (rand() % 2 == 0) ? pop[p1][s] : pop[p2][s];
                if ((double)rand() / RAND_MAX < 0.20) {
                    child[s].x += ((double)rand() / RAND_MAX) * 4.0 - 2.0;
                    child[s].y += ((double)rand() / RAND_MAX) * 4.0 - 2.0;
                    if (child[s].x < 0) child[s].x = 0;
                    if (child[s].x > GRID_SIZE) child[s].x = GRID_SIZE;
                    if (child[s].y < 0) child[s].y = 0;
                    if (child[s].y > GRID_SIZE) child[s].y = GRID_SIZE;
                }
                if ((double)rand() / RAND_MAX < 0.08) child[s].active = 1 - child[s].active;
            }
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n=== Optimized Sensor Positions ===\n";
    int idx = 1;
    for (int s = 0; s < MAX_SENSORS; s++) {
        if (bestChrom[s].active) {
            cout << "  Sensor " << idx++ << ": (" << fixed << setprecision(2)
                 << bestChrom[s].x << ", " << bestChrom[s].y << ")\n";
        }
    }
    cout << "Active Sensors Used : " << bestAct << " / " << MAX_SENSORS << "\n";
    cout << "Area Covered        : " << bestCov << "%\n";

    return 0;
}
