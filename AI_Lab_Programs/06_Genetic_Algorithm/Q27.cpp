/*
 * Problem 27: Production Scheduling Optimization using Genetic Algorithm
 * Description:
 *   5 products, each with a sequence of operations across 3 machines with
 *   limited machine availability windows.
 *   Chromosome: operation-based permutation (5 products x 3 ops = 15 genes,
 *   each product ID 0..4 appears 3 times).
 *   Decodes schedule respecting operation dependencies and machine availability,
 *   minimizing total completion time (makespan).
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int NUM_PROD = 5;
const int NUM_MACH = 3;

struct OpSpec {
    int machine;
    int duration;
};

int decodeMakespan(const vector<int>& chrom, const OpSpec ops[NUM_PROD][NUM_MACH],
                   const int machStartAvail[NUM_MACH]) {
    int nextOp[NUM_PROD] = {0};
    int prodReady[NUM_PROD] = {0};
    int machFree[NUM_MACH];
    for (int m = 0; m < NUM_MACH; m++) machFree[m] = machStartAvail[m];

    int makespan = 0;
    for (size_t i = 0; i < chrom.size(); i++) {
        int p = chrom[i];
        int opIdx = nextOp[p]++;
        int m = ops[p][opIdx].machine;
        int dur = ops[p][opIdx].duration;

        int start = max(prodReady[p], machFree[m]);
        int finish = start + dur;
        prodReady[p] = finish;
        machFree[m] = finish;
        if (finish > makespan) makespan = finish;
    }
    return makespan;
}

// Precedence Preservative Crossover (PPX) for multiset permutations
vector<int> ppxCrossover(const vector<int>& p1, const vector<int>& p2) {
    int len = (int)p1.size();
    vector<int> a = p1, b = p2, child;
    for (int i = 0; i < len; i++) {
        bool pickFirst = (rand() % 2 == 0);
        int gene = pickFirst ? a.front() : b.front();
        child.push_back(gene);

        // Remove one occurrence of 'gene' from both a and b
        a.erase(find(a.begin(), a.end(), gene));
        b.erase(find(b.begin(), b.end(), gene));
    }
    return child;
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q27: Manufacturing Makespan (Genetic Algorithm)\n";
    cout << "====================================================\n";
    cout << "1. Use built-in 5 products x 3 machines problem\n";
    cout << "2. Enter custom generation count (>= 10)\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    int generations = 80;
    if (choice == 2) {
        cout << "Enter generations (>= 10): ";
        while (!(cin >> generations) || generations < 10) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input: ";
        }
    }

    OpSpec ops[NUM_PROD][NUM_MACH] = {
        {{0, 4}, {1, 3}, {2, 5}},
        {{1, 5}, {0, 2}, {2, 4}},
        {{2, 3}, {1, 6}, {0, 3}},
        {{0, 6}, {2, 2}, {1, 4}},
        {{1, 4}, {2, 5}, {0, 3}}
    };
    int machAvail[NUM_MACH] = {0, 2, 1}; // Machine earliest available times

    vector<int> base;
    for (int p = 0; p < NUM_PROD; p++) {
        for (int k = 0; k < NUM_MACH; k++) base.push_back(p);
    }

    const int POP_SIZE = 50;
    vector<vector<int>> pop(POP_SIZE);
    for (int i = 0; i < POP_SIZE; i++) {
        pop[i] = base;
        random_shuffle(pop[i].begin(), pop[i].end());
    }

    vector<int> initBest = pop[0];
    int initMk = decodeMakespan(pop[0], ops, machAvail);
    for (int i = 1; i < POP_SIZE; i++) {
        int mk = decodeMakespan(pop[i], ops, machAvail);
        if (mk < initMk) { initMk = mk; initBest = pop[i]; }
    }

    cout << "\nInitial Best Makespan: " << initMk << " time units\n\n";

    vector<int> bestChrom = initBest;
    int bestMk = initMk;

    cout << "--- Generations Progress ---\n";
    for (int gen = 1; gen <= generations; gen++) {
        vector<int> mks(POP_SIZE);
        for (int i = 0; i < POP_SIZE; i++) {
            mks[i] = decodeMakespan(pop[i], ops, machAvail);
            if (mks[i] < bestMk) { bestMk = mks[i]; bestChrom = pop[i]; }
        }

        if (gen == 1 || gen % 15 == 0 || gen == generations) {
            cout << "Gen " << setw(3) << gen << " | Best Makespan: " << bestMk
                 << " | Fitness: " << fixed << setprecision(4) << (100.0 / bestMk) << "\n";
        }

        vector<vector<int>> nextPop;
        nextPop.push_back(bestChrom);
        while ((int)nextPop.size() < POP_SIZE) {
            int p1 = rand() % POP_SIZE, p2 = rand() % POP_SIZE;
            for (int k = 0; k < 2; k++) {
                int c1 = rand() % POP_SIZE, c2 = rand() % POP_SIZE;
                if (mks[c1] < mks[p1]) p1 = c1;
                if (mks[c2] < mks[p2]) p2 = c2;
            }
            vector<int> child = ppxCrossover(pop[p1], pop[p2]);
            if ((double)rand() / RAND_MAX < 0.25) {
                swap(child[rand() % child.size()], child[rand() % child.size()]);
            }
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n=== Optimized Production Schedule ===\n";
    int nextOp[NUM_PROD] = {0}, prodReady[NUM_PROD] = {0};
    int machFree[NUM_MACH] = {machAvail[0], machAvail[1], machAvail[2]};
    for (size_t i = 0; i < bestChrom.size(); i++) {
        int p = bestChrom[i];
        int opIdx = nextOp[p]++;
        int m = ops[p][opIdx].machine;
        int dur = ops[p][opIdx].duration;
        int start = max(prodReady[p], machFree[m]);
        int finish = start + dur;
        prodReady[p] = finish;
        machFree[m] = finish;
        cout << "  Product P" << (p + 1) << " Op" << (opIdx + 1)
             << " on Machine M" << (m + 1) << " -> [" << start << ", " << finish << "]\n";
    }
    cout << "Minimum Total Production Time (Makespan): " << bestMk << " units\n";

    return 0;
}
