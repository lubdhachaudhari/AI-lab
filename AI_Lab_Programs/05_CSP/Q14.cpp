/*
 * Problem 14: Examination Timetable Scheduling using CSP
 * Description:
 *   Schedules 5 subjects (AI, Computer Networks, DBMS, Operating Systems,
 *   Machine Learning) across 3 days with 4 time slots per day (12 slots total).
 *   Subjects sharing common students cannot be scheduled in the same slot.
 *   Uses CSP backtracking search and displays variable assignments and status.
 */

#include <iostream>
#include <vector>
#include <string>

using namespace std;

bool isConsistent(int subj, int slot, const vector<int>& assignment, const vector<vector<bool>>& conflict) {
    for (int other = 0; other < subj; other++) {
        if (conflict[subj][other] && assignment[other] == slot) {
            return false;
        }
    }
    return true;
}

bool solveCSP(int idx, int numSubj, int numSlots, vector<int>& assignment, const vector<vector<bool>>& conflict) {
    if (idx == numSubj) return true;

    for (int slot = 0; slot < numSlots; slot++) {
        if (isConsistent(idx, slot, assignment, conflict)) {
            assignment[idx] = slot;
            if (solveCSP(idx + 1, numSubj, numSlots, assignment, conflict)) return true;
            assignment[idx] = -1;
        }
    }
    return false;
}

int main() {
    cout << "====================================================\n";
    cout << " Q14: Examination Timetable Scheduling (CSP)\n";
    cout << "====================================================\n";
    cout << "1. Use built-in 5 subjects and common-student conflicts\n";
    cout << "2. Enter custom conflict pairs between the 5 subjects\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    const int NUM_SUBJ = 5;
    const int DAYS = 3;
    const int SLOTS_PER_DAY = 4;
    const int TOTAL_SLOTS = DAYS * SLOTS_PER_DAY;

    vector<string> subjects = {
        "Artificial Intelligence",
        "Computer Networks",
        "DBMS",
        "Operating Systems",
        "Machine Learning"
    };

    vector<vector<bool>> conflict(NUM_SUBJ, vector<bool>(NUM_SUBJ, false));

    if (choice == 1) {
        // Sample common-student conflicts
        auto addConflict = [&](int a, int b) {
            conflict[a][b] = conflict[b][a] = true;
        };
        addConflict(0, 1); // AI & CN
        addConflict(0, 4); // AI & ML
        addConflict(1, 2); // CN & DBMS
        addConflict(2, 3); // DBMS & OS
        addConflict(3, 4); // OS & ML
        addConflict(0, 2); // AI & DBMS
    } else {
        cout << "Subjects:\n";
        for (int i = 0; i < NUM_SUBJ; i++) cout << "  " << i << ": " << subjects[i] << "\n";
        int p;
        cout << "Enter number of conflicting subject pairs: ";
        while (!(cin >> p) || p < 0) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input: ";
        }
        for (int i = 0; i < p; i++) {
            int a, b;
            cout << "Pair " << i + 1 << " (subject_idx1 subject_idx2): ";
            cin >> a >> b;
            if (a < 0 || a >= NUM_SUBJ || b < 0 || b >= NUM_SUBJ || a == b) {
                cout << "Invalid pair. Re-enter.\n";
                i--;
                continue;
            }
            conflict[a][b] = conflict[b][a] = true;
        }
    }

    vector<int> assignment(NUM_SUBJ, -1);
    bool solved = solveCSP(0, NUM_SUBJ, TOTAL_SLOTS, assignment, conflict);

    cout << "\n--- CSP Solution ---\n";
    cout << "Valid Solution Found: " << (solved ? "YES" : "NO") << "\n";
    if (solved) {
        for (int i = 0; i < NUM_SUBJ; i++) {
            int day = assignment[i] / SLOTS_PER_DAY + 1;
            int slot = assignment[i] % SLOTS_PER_DAY + 1;
            cout << "  Variable [" << subjects[i] << "] = Day " << day << ", Slot " << slot << "\n";
        }
    }

    return 0;
}
