/*
 * Problem 58: Examination Timetable Optimization using ACO
 * Description:
 *   Schedules 10 subjects across 15 time slots (5 days x 3 slots/day).
 *   Ants assign each subject to a time slot guided by pheromone matrix
 *   tau[subject][slot] and conflict-avoidance heuristic.
 *   Penalizes simultaneous exams with common students and updates pheromones.
 */

#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int N_SUBJ = 10;
const int N_SLOTS = 15;

double rand01() { return (double)rand() / RAND_MAX; }

int countConflicts(const vector<int>& tt, const int common[N_SUBJ][N_SUBJ]) {
    int conf = 0;
    for (int i = 0; i < N_SUBJ; i++) {
        for (int j = i + 1; j < N_SUBJ; j++) {
            if (common[i][j] > 0 && tt[i] == tt[j]) conf += common[i][j];
        }
    }
    return conf;
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q58: Exam Timetable Optimization (ACO)\n";
    cout << "====================================================\n";
    cout << "Enter ACO iterations (e.g., 50, or 1 for default 50): ";

    int maxIter;
    while (!(cin >> maxIter) || maxIter < 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input: ";
    }
    if (maxIter == 1) maxIter = 50;

    string names[N_SUBJ] = {"AI", "CN", "DBMS", "OS", "ML", "Algo", "Compiler", "SE", "Security", "Cloud"};
    int common[N_SUBJ][N_SUBJ] = {0};
    auto addC = [&](int a, int b, int w) { common[a][b] = common[b][a] = w; };
    addC(0, 1, 30); addC(0, 4, 45); addC(0, 5, 25); addC(1, 2, 40); addC(1, 8, 20);
    addC(2, 3, 35); addC(2, 9, 15); addC(3, 5, 30); addC(3, 6, 25); addC(4, 9, 35);
    addC(5, 6, 20); addC(6, 7, 30); addC(7, 8, 25); addC(8, 9, 20);

    double tau[N_SUBJ][N_SLOTS];
    for (int s = 0; s < N_SUBJ; s++)
        for (int t = 0; t < N_SLOTS; t++)
            tau[s][t] = 1.0;

    const int NUM_ANTS = 20;
    vector<int> bestTT(N_SUBJ, 0);
    int bestConf = 100000;

    cout << "\n--- ACO Timetable Construction ---\n";
    for (int it = 1; it <= maxIter; it++) {
        vector<vector<int>> tts(NUM_ANTS, vector<int>(N_SUBJ, -1));
        vector<int> confs(NUM_ANTS);

        for (int k = 0; k < NUM_ANTS; k++) {
            for (int s = 0; s < N_SUBJ; s++) {
                double probs[N_SLOTS] = {0}, sumP = 0.0;
                for (int t = 0; t < N_SLOTS; t++) {
                    int localConf = 0;
                    for (int prev = 0; prev < s; prev++) {
                        if (tts[k][prev] == t) localConf += common[s][prev];
                    }
                    double eta = 1.0 / (1.0 + localConf * 10.0);
                    probs[t] = tau[s][t] * pow(eta, 2.0);
                    sumP += probs[t];
                }
                double r = rand01() * sumP, cum = 0.0;
                int chosen = 0;
                for (int t = 0; t < N_SLOTS; t++) {
                    cum += probs[t]; chosen = t; if (cum >= r) break;
                }
                tts[k][s] = chosen;
            }
            confs[k] = countConflicts(tts[k], common);
            if (confs[k] < bestConf) { bestConf = confs[k]; bestTT = tts[k]; }
        }

        for (int s = 0; s < N_SUBJ; s++)
            for (int t = 0; t < N_SLOTS; t++)
                tau[s][t] = max(0.05, 0.65 * tau[s][t]);

        for (int k = 0; k < NUM_ANTS; k++) {
            double dep = 10.0 / (1.0 + confs[k]);
            for (int s = 0; s < N_SUBJ; s++) tau[s][tts[k][s]] += dep;
        }

        if (it == 1 || it % 10 == 0 || it == maxIter) {
            cout << "Iter " << setw(2) << it << " | Minimum Student Conflicts: " << bestConf << "\n";
        }
    }

    cout << "\n=== Optimized Examination Timetable (ACO) ===\n";
    for (int s = 0; s < N_SUBJ; s++) {
        int day = bestTT[s] / 3 + 1;
        int slot = bestTT[s] % 3 + 1;
        cout << "  " << left << setw(10) << names[s] << " -> Day " << day << ", Slot " << slot << "\n";
    }
    cout << "Total Conflicting Students: " << bestConf << "\n";

    return 0;
}
