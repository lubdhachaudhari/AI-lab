/*
 * Problem 25: Examination Timetable Optimization using Genetic Algorithm
 * Description:
 *   Schedules 10 subjects across 5 days with 3 time slots per day (15 slots).
 *   Chromosome: integer array of length 10 where gene[s] is the slot (0..14).
 *   Fitness penalizes common-student conflicts in the same slot and uneven
 *   same-day clustering, maximizing conflict-free scheduling.
 */

#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int NUM_SUBJ = 10;
const int NUM_DAYS = 5;
const int SLOTS_DAY = 3;
const int TOTAL_SLOTS = NUM_DAYS * SLOTS_DAY;

int evaluateTimetable(const vector<int>& chrom, const int commonStudents[NUM_SUBJ][NUM_SUBJ], int& conflicts) {
    conflicts = 0;
    int sameDayPenalty = 0;
    for (int i = 0; i < NUM_SUBJ; i++) {
        for (int j = i + 1; j < NUM_SUBJ; j++) {
            if (commonStudents[i][j] > 0) {
                if (chrom[i] == chrom[j]) {
                    conflicts += commonStudents[i][j];
                } else if (chrom[i] / SLOTS_DAY == chrom[j] / SLOTS_DAY) {
                    sameDayPenalty += 1;
                }
            }
        }
    }
    int penalty = conflicts * 100 + sameDayPenalty * 2;
    return 10000 - penalty;
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q25: Exam Timetable Optimization (Genetic Algorithm)\n";
    cout << "====================================================\n";
    cout << "1. Use built-in 10 subjects & student conflict matrix\n";
    cout << "2. Enter custom generation count (>= 10)\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    int generations = 100;
    if (choice == 2) {
        cout << "Enter generations (>= 10): ";
        while (!(cin >> generations) || generations < 10) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input: ";
        }
    }

    vector<string> subjNames = {
        "AI", "CN", "DBMS", "OS", "ML",
        "Algorithms", "Compiler", "SE", "Security", "Cloud"
    };

    int common[NUM_SUBJ][NUM_SUBJ] = {0};
    auto addConflict = [&](int a, int b, int students) {
        common[a][b] = common[b][a] = students;
    };
    addConflict(0, 1, 30); addConflict(0, 4, 45); addConflict(0, 5, 25);
    addConflict(1, 2, 40); addConflict(1, 8, 20); addConflict(2, 3, 35);
    addConflict(2, 9, 15); addConflict(3, 5, 30); addConflict(3, 6, 25);
    addConflict(4, 9, 35); addConflict(5, 6, 20); addConflict(6, 7, 30);
    addConflict(7, 8, 25); addConflict(8, 9, 20);

    const int POP_SIZE = 60;
    vector<vector<int>> pop(POP_SIZE, vector<int>(NUM_SUBJ));
    for (int i = 0; i < POP_SIZE; i++) {
        for (int s = 0; s < NUM_SUBJ; s++) pop[i][s] = rand() % TOTAL_SLOTS;
    }

    int initConf = 0;
    vector<int> initBest = pop[0];
    int initFit = evaluateTimetable(pop[0], common, initConf);
    for (int i = 1; i < POP_SIZE; i++) {
        int c = 0;
        int f = evaluateTimetable(pop[i], common, c);
        if (f > initFit) {
            initFit = f;
            initBest = pop[i];
            initConf = c;
        }
    }

    cout << "\nInitial Best Fitness: " << initFit << " (Conflicting Students = " << initConf << ")\n\n";

    vector<int> bestChrom = initBest;
    int bestFit = initFit;
    int bestConf = initConf;

    cout << "--- Fitness Improvement Over Generations ---\n";
    for (int gen = 1; gen <= generations; gen++) {
        vector<int> fit(POP_SIZE);
        for (int i = 0; i < POP_SIZE; i++) {
            int c = 0;
            fit[i] = evaluateTimetable(pop[i], common, c);
            if (fit[i] > bestFit) {
                bestFit = fit[i];
                bestChrom = pop[i];
                bestConf = c;
            }
        }

        if (gen == 1 || gen % 20 == 0 || gen == generations) {
            cout << "Gen " << setw(3) << gen << " | Best Fitness: " << bestFit
                 << " | Conflicts: " << bestConf << "\n";
        }

        vector<vector<int>> nextPop;
        nextPop.push_back(bestChrom);
        while ((int)nextPop.size() < POP_SIZE) {
            int p1 = rand() % POP_SIZE, p2 = rand() % POP_SIZE;
            for (int k = 0; k < 2; k++) {
                int c1 = rand() % POP_SIZE, c2 = rand() % POP_SIZE;
                if (fit[c1] > fit[p1]) p1 = c1;
                if (fit[c2] > fit[p2]) p2 = c2;
            }
            int cut = rand() % NUM_SUBJ;
            vector<int> child(NUM_SUBJ);
            for (int s = 0; s < NUM_SUBJ; s++) {
                child[s] = (s < cut) ? pop[p1][s] : pop[p2][s];
                if ((double)rand() / RAND_MAX < 0.15) child[s] = rand() % TOTAL_SLOTS;
            }
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n=== Optimized Examination Timetable ===\n";
    for (int s = 0; s < NUM_SUBJ; s++) {
        int day = bestChrom[s] / SLOTS_DAY + 1;
        int slot = bestChrom[s] % SLOTS_DAY + 1;
        cout << "  " << left << setw(12) << subjNames[s] << " -> Day " << day << ", Slot " << slot << "\n";
    }
    cout << "Final Fitness Score  : " << bestFit << "\n";
    cout << "Remaining Conflicts  : " << bestConf << "\n";

    return 0;
}
