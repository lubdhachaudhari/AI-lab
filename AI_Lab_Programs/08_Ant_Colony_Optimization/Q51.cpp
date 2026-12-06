/*
 * Problem 51: Manufacturing Job Scheduling using ACO
 * Description:
 *   5 machines and 10 production jobs with processing times, machine assignments,
 *   and precedence dependencies. Ants construct feasible topological job sequences
 *   using pheromone trails and shortest-processing-time heuristic, minimizing
 *   total completion time (makespan).
 */

#include <iostream>
#include <vector>
#include <cstdlib>
#include <cmath>
#include <iomanip>

using namespace std;

const int N_JOBS = 10;
const int N_MACH = 5;

struct Job {
    int machine;
    int procTime;
    int prereq; // -1 if none
};

double rand01() { return (double)rand() / RAND_MAX; }

int evalJobSeq(const vector<int>& seq, const Job jobs[N_JOBS]) {
    int machFree[N_MACH] = {0};
    int jobFinish[N_JOBS] = {0};
    int makespan = 0;
    for (size_t i = 0; i < seq.size(); i++) {
        int j = seq[i];
        int ready = (jobs[j].prereq == -1) ? 0 : jobFinish[jobs[j].prereq];
        int m = jobs[j].machine;
        int start = max(ready, machFree[m]);
        int finish = start + jobs[j].procTime;
        machFree[m] = finish;
        jobFinish[j] = finish;
        if (finish > makespan) makespan = finish;
    }
    return makespan;
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q51: Production Job Scheduling (ACO)\n";
    cout << "====================================================\n";
    cout << "Enter ACO iterations (e.g., 50, or 1 for default 50): ";

    int maxIter;
    while (!(cin >> maxIter) || maxIter < 1) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input: ";
    }
    if (maxIter == 1) maxIter = 50;

    Job jobs[N_JOBS] = {
        {0, 4, -1}, {1, 6, -1}, {2, 3, 0},  {3, 5, 1},  {4, 7, -1},
        {0, 5, 2},  {1, 4, 3},  {2, 6, 4},  {3, 3, 5},  {4, 5, 6}
    };

    // Pheromone tau[pos][job] representing desirability of placing 'job' at sequence position 'pos'
    double tau[N_JOBS][N_JOBS];
    for (int p = 0; p < N_JOBS; p++)
        for (int j = 0; j < N_JOBS; j++)
            tau[p][j] = 1.0;

    const int NUM_ANTS = 20;
    vector<int> bestSeq;
    int bestMk = 100000;

    cout << "\n--- ACO Job Sequencing ---\n";
    for (int it = 1; it <= maxIter; it++) {
        vector<vector<int>> seqs(NUM_ANTS);
        vector<int> mks(NUM_ANTS);

        for (int k = 0; k < NUM_ANTS; k++) {
            vector<bool> done(N_JOBS, false);
            for (int pos = 0; pos < N_JOBS; pos++) {
                double probs[N_JOBS] = {0}, sumP = 0.0;
                for (int j = 0; j < N_JOBS; j++) {
                    if (!done[j] && (jobs[j].prereq == -1 || done[jobs[j].prereq])) {
                        double eta = 1.0 / jobs[j].procTime;
                        probs[j] = tau[pos][j] * pow(eta, 1.5);
                        sumP += probs[j];
                    }
                }
                double r = rand01() * sumP, cum = 0.0;
                int chosen = -1;
                for (int j = 0; j < N_JOBS; j++) {
                    if (probs[j] > 0) {
                        cum += probs[j];
                        chosen = j;
                        if (cum >= r) break;
                    }
                }
                done[chosen] = true;
                seqs[k].push_back(chosen);
            }
            mks[k] = evalJobSeq(seqs[k], jobs);
            if (mks[k] < bestMk) { bestMk = mks[k]; bestSeq = seqs[k]; }
        }

        for (int p = 0; p < N_JOBS; p++)
            for (int j = 0; j < N_JOBS; j++)
                tau[p][j] = max(0.05, 0.6 * tau[p][j]);

        for (int k = 0; k < NUM_ANTS; k++) {
            double dep = 40.0 / mks[k];
            for (int p = 0; p < N_JOBS; p++) tau[p][seqs[k][p]] += dep;
        }

        if (it == 1 || it % 10 == 0 || it == maxIter) {
            cout << "Iter " << setw(2) << it << " | Best Makespan: " << bestMk
                 << " units | Pheromone[0][J" << (bestSeq[0] + 1) << "]="
                 << fixed << setprecision(3) << tau[0][bestSeq[0]] << "\n";
        }
    }

    cout << "\n=== Optimized Job Sequence (ACO) ===\n";
    for (size_t i = 0; i < bestSeq.size(); i++) {
        int j = bestSeq[i];
        cout << "J" << (j + 1) << "(M" << (jobs[j].machine + 1) << ",t=" << jobs[j].procTime << ")";
        if (i + 1 < bestSeq.size()) cout << " -> ";
    }
    cout << "\nMinimum Completion Time (Makespan): " << bestMk << " units\n";

    return 0;
}
