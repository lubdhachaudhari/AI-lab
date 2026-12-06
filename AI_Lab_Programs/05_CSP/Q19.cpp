/*
 * Problem 19: Manufacturing Job Scheduling using CSP
 * Description:
 *   Models job operations as variables and possible start times as domains.
 *   Each operation requires a specific machine and processing time.
 *   Constraints:
 *     1) Two operations cannot use the same machine simultaneously.
 *     2) Operations within the same job must follow precedence order.
 */

#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Operation {
    string name;
    int jobId;
    int opOrder;
    int machineId;
    int duration;
};

bool solveJobCSP(int opIdx, int maxTime, const vector<Operation>& ops, vector<int>& startTime) {
    if (opIdx == (int)ops.size()) return true;

    const Operation& cur = ops[opIdx];
    int earliest = 0;
    // Precedence check within the same job
    for (int prev = 0; prev < opIdx; prev++) {
        if (ops[prev].jobId == cur.jobId && ops[prev].opOrder < cur.opOrder) {
            int finishPrev = startTime[prev] + ops[prev].duration;
            if (finishPrev > earliest) earliest = finishPrev;
        }
    }

    for (int t = earliest; t + cur.duration <= maxTime; t++) {
        // Machine non-overlap check
        bool conflict = false;
        for (int prev = 0; prev < opIdx; prev++) {
            if (ops[prev].machineId == cur.machineId) {
                int s1 = t, e1 = t + cur.duration;
                int s2 = startTime[prev], e2 = startTime[prev] + ops[prev].duration;
                if (!(e1 <= s2 || e2 <= s1)) {
                    conflict = true;
                    break;
                }
            }
        }
        if (conflict) continue;

        startTime[opIdx] = t;
        if (solveJobCSP(opIdx + 1, maxTime, ops, startTime)) return true;
        startTime[opIdx] = -1;
    }
    return false;
}

int main() {
    cout << "====================================================\n";
    cout << " Q19: Manufacturing Job Scheduling (CSP)\n";
    cout << "====================================================\n";
    cout << "1. Use built-in 3 jobs x 2 operations schedule\n";
    cout << "2. Enter custom scheduling horizon (max time)\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    int maxTime = 12;
    if (choice == 2) {
        cout << "Enter maximum schedule horizon (time units, e.g. 10): ";
        while (!(cin >> maxTime) || maxTime < 1) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input: ";
        }
    }

    vector<Operation> ops = {
        {"Job1_Op1", 1, 1, 0, 3},
        {"Job1_Op2", 1, 2, 1, 2},
        {"Job2_Op1", 2, 1, 1, 4},
        {"Job2_Op2", 2, 2, 0, 2},
        {"Job3_Op1", 3, 1, 0, 2},
        {"Job3_Op2", 3, 2, 2, 3}
    };

    vector<int> startTime(ops.size(), -1);
    bool solved = solveJobCSP(0, maxTime, ops, startTime);

    cout << "\n--- CSP Job Schedule Result (Horizon = " << maxTime << ") ---\n";
    cout << "Valid Solution Found: " << (solved ? "YES" : "NO") << "\n";
    if (solved) {
        int makespan = 0;
        for (size_t i = 0; i < ops.size(); i++) {
            int finish = startTime[i] + ops[i].duration;
            if (finish > makespan) makespan = finish;
            cout << "  " << ops[i].name << " (Machine M" << (ops[i].machineId + 1)
                 << ", dur=" << ops[i].duration << ") -> [" << startTime[i] << ", " << finish << "]\n";
        }
        cout << "Total Schedule Completion Time: " << makespan << " units\n";
    } else {
        cout << "Horizon " << maxTime << " is too tight to satisfy all precedence and machine constraints.\n";
    }

    return 0;
}
