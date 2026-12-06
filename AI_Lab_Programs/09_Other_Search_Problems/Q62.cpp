/*
 * Problem 62: College Timetable Generator using CSP Algorithm
 * Description:
 *   Schedules 5 courses across 4 available time slots and 3 classrooms:
 *     AI   : Faculty A, Group 1
 *     CN   : Faculty B, Group 1
 *     DBMS : Faculty A, Group 2
 *     OS   : Faculty C, Group 2
 *     ML   : Faculty B, Group 3
 *   Models courses as CSP variables, (Slot, Classroom) pairs as domains,
 *   and enforces no-faculty-clash, no-student-group-clash, and no-room-clash
 *   constraints using CSP Backtracking with Forward Checking.
 */

#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Course {
    string code;
    string faculty;
    string group;
};

struct SlotRoom {
    int slot;
    int room;
};

bool consistentCSP(int cIdx, const SlotRoom& val, const vector<Course>& courses,
                   const vector<SlotRoom>& assign) {
    for (int prev = 0; prev < cIdx; prev++) {
        if (assign[prev].slot == val.slot) {
            if (assign[prev].room == val.room) return false;
            if (courses[prev].faculty == courses[cIdx].faculty) return false;
            if (courses[prev].group == courses[cIdx].group) return false;
        }
    }
    return true;
}

// Forward checking: ensure every unassigned variable still has >= 1 valid domain value
bool forwardCheckOK(int cIdx, const vector<Course>& courses,
                    const vector<vector<SlotRoom>>& domains, const vector<SlotRoom>& assign) {
    for (int future = cIdx + 1; future < (int)courses.size(); future++) {
        bool hasValid = false;
        for (size_t d = 0; d < domains[future].size(); d++) {
            const SlotRoom& cand = domains[future][d];
            bool ok = true;
            for (int prev = 0; prev <= cIdx; prev++) {
                if (assign[prev].slot == cand.slot) {
                    if (assign[prev].room == cand.room ||
                        courses[prev].faculty == courses[future].faculty ||
                        courses[prev].group == courses[future].group) {
                        ok = false;
                        break;
                    }
                }
            }
            if (ok) { hasValid = true; break; }
        }
        if (!hasValid) return false;
    }
    return true;
}

bool solveTimetableCSP(int cIdx, const vector<Course>& courses,
                       const vector<vector<SlotRoom>>& domains,
                       vector<SlotRoom>& assign, int& backtracks) {
    if (cIdx == (int)courses.size()) return true;

    for (size_t d = 0; d < domains[cIdx].size(); d++) {
        SlotRoom cand = domains[cIdx][d];
        if (consistentCSP(cIdx, cand, courses, assign)) {
            assign[cIdx] = cand;
            if (forwardCheckOK(cIdx, courses, domains, assign)) {
                if (solveTimetableCSP(cIdx + 1, courses, domains, assign, backtracks)) {
                    return true;
                }
            }
            assign[cIdx] = {-1, -1};
        }
    }
    backtracks++;
    return false;
}

int main() {
    cout << "====================================================\n";
    cout << " Q62: College Timetable Generator (CSP Algorithm)\n";
    cout << "====================================================\n";
    cout << "1. Run with 4 time slots and 3 classrooms (Problem default)\n";
    cout << "2. Enter custom number of time slots and classrooms\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    int numSlots = 4, numRooms = 3;
    if (choice == 2) {
        cout << "Enter number of time slots (>= 1) and classrooms (>= 1): ";
        while (!(cin >> numSlots >> numRooms) || numSlots < 1 || numRooms < 1) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input: ";
        }
    }

    vector<Course> courses = {
        {"AI",   "Faculty_A", "Group_1"},
        {"CN",   "Faculty_B", "Group_1"},
        {"DBMS", "Faculty_A", "Group_2"},
        {"OS",   "Faculty_C", "Group_2"},
        {"ML",   "Faculty_B", "Group_3"}
    };

    int N = (int)courses.size();
    vector<vector<SlotRoom>> domains(N);
    for (int i = 0; i < N; i++) {
        for (int s = 0; s < numSlots; s++) {
            for (int r = 0; r < numRooms; r++) {
                domains[i].push_back({s, r});
            }
        }
    }

    vector<SlotRoom> assign(N, {-1, -1});
    int backtracks = 0;
    bool solved = solveTimetableCSP(0, courses, domains, assign, backtracks);

    cout << "\n--- CSP Timetable Solution ---\n";
    cout << "Valid Solution Found: " << (solved ? "YES" : "NO") << "\n";
    cout << "Backtracks          : " << backtracks << "\n\n";

    if (solved) {
        for (int i = 0; i < N; i++) {
            cout << "  Variable [" << courses[i].code << "] (" << courses[i].faculty << ", "
                 << courses[i].group << ") = Time Slot " << (assign[i].slot + 1)
                 << ", Classroom R" << (assign[i].room + 1) << "\n";
        }
    } else {
        cout << "No valid timetable satisfies all faculty, student-group, and classroom constraints.\n";
    }

    return 0;
}
