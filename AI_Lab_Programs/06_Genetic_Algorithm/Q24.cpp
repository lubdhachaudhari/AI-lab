/*
 * Problem 24: Optimal Employee-Task Assignment using Genetic Algorithm
 * Description:
 *   8 employees and 8 software development tasks.
 *   Chromosome: permutation of size 8 where gene[i] is the task assigned to employee i.
 *   Ensures every task is assigned to exactly one employee.
 *   Maximizes total employee-task compatibility / productivity score.
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int N = 8;

int calcProductivity(const vector<int>& assign, const int compat[N][N]) {
    int total = 0;
    for (int e = 0; e < N; e++) {
        total += compat[e][assign[e]];
    }
    return total;
}

vector<int> orderCrossover(const vector<int>& p1, const vector<int>& p2) {
    vector<int> child(N, -1);
    int a = rand() % N, b = rand() % N;
    if (a > b) swap(a, b);
    vector<bool> used(N, false);

    for (int i = a; i <= b; i++) {
        child[i] = p1[i];
        used[p1[i]] = true;
    }
    int idx = (b + 1) % N;
    for (int i = 0; i < N; i++) {
        int gene = p2[(b + 1 + i) % N];
        if (!used[gene]) {
            child[idx] = gene;
            used[gene] = true;
            idx = (idx + 1) % N;
        }
    }
    return child;
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q24: Employee-Task Assignment (Genetic Algorithm)\n";
    cout << "====================================================\n";
    cout << "1. Use built-in 8x8 compatibility matrix\n";
    cout << "2. Enter custom GA generations (>= 10)\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    int generations = 80;
    if (choice == 2) {
        cout << "Enter number of generations (>= 10): ";
        while (!(cin >> generations) || generations < 10) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input: ";
        }
    }

    // Productivity score of Employee i on Task j (out of 100)
    int compat[N][N] = {
        {92, 65, 70, 55, 80, 60, 75, 50},
        {60, 95, 72, 68, 55, 85, 62, 70},
        {58, 70, 90, 75, 64, 60, 82, 66},
        {75, 62, 68, 94, 70, 58, 65, 80},
        {82, 55, 60, 72, 96, 68, 59, 64},
        {64, 80, 58, 60, 70, 91, 74, 62},
        {70, 68, 84, 62, 65, 72, 93, 58},
        {52, 66, 61, 78, 69, 64, 70, 95}
    };

    const int POP_SIZE = 50;
    vector<vector<int>> pop(POP_SIZE);
    vector<int> base = {0, 1, 2, 3, 4, 5, 6, 7};
    for (int i = 0; i < POP_SIZE; i++) {
        pop[i] = base;
        random_shuffle(pop[i].begin(), pop[i].end());
    }

    vector<int> initBest = pop[0];
    int initScore = calcProductivity(pop[0], compat);
    for (int i = 1; i < POP_SIZE; i++) {
        int s = calcProductivity(pop[i], compat);
        if (s > initScore) {
            initScore = s;
            initBest = pop[i];
        }
    }

    cout << "\nInitial Best Assignment Score: " << initScore << "\n";

    vector<int> bestAssign = initBest;
    int bestScore = initScore;

    cout << "\n--- Generation Progress ---\n";
    for (int gen = 1; gen <= generations; gen++) {
        vector<int> scores(POP_SIZE);
        for (int i = 0; i < POP_SIZE; i++) {
            scores[i] = calcProductivity(pop[i], compat);
            if (scores[i] > bestScore) {
                bestScore = scores[i];
                bestAssign = pop[i];
            }
        }

        if (gen == 1 || gen % 15 == 0 || gen == generations) {
            cout << "Gen " << setw(3) << gen << " | Best Productivity Score: " << bestScore << "\n";
        }

        vector<vector<int>> nextPop;
        nextPop.push_back(bestAssign);

        while ((int)nextPop.size() < POP_SIZE) {
            int p1 = rand() % POP_SIZE;
            for (int k = 0; k < 2; k++) {
                int c = rand() % POP_SIZE;
                if (scores[c] > scores[p1]) p1 = c;
            }
            int p2 = rand() % POP_SIZE;
            for (int k = 0; k < 2; k++) {
                int c = rand() % POP_SIZE;
                if (scores[c] > scores[p2]) p2 = c;
            }
            vector<int> child = orderCrossover(pop[p1], pop[p2]);
            if ((double)rand() / RAND_MAX < 0.25) {
                swap(child[rand() % N], child[rand() % N]);
            }
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n=== Optimal Employee-Task Allocation ===\n";
    for (int e = 0; e < N; e++) {
        cout << "  Employee " << (e + 1) << " -> Task " << (bestAssign[e] + 1)
             << " (Compatibility = " << compat[e][bestAssign[e]] << ")\n";
    }
    cout << "Maximum Total Productivity Score: " << bestScore << "\n";

    return 0;
}
