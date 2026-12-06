/*
 * Problem 61: College Timetable Generator using Search Algorithm (BFS State-Space Search)
 * Description:
 *   Schedules 5 courses across 4 available time slots and 3 classrooms:
 *     AI   : Faculty A, Group 1
 *     CN   : Faculty B, Group 1
 *     DBMS : Faculty A, Group 2
 *     OS   : Faculty C, Group 2
 *     ML   : Faculty B, Group 3
 *   Constraints:
 *     - Same faculty member cannot teach two courses simultaneously.
 *     - Same student group cannot attend two courses simultaneously.
 *     - Same classroom cannot host two courses in the same time slot.
 *   Uses Breadth-First State-Space Search to generate a valid timetable.
 */

#include <iostream>
#include <vector>
#include <queue>
#include <string>

using namespace std;

struct Course {
    string code;
    string faculty;
    string group;
};

struct Assignment {
    int slot; // 0..3
    int room; // 0..2
};

struct SearchState {
    int nextCourse;
    vector<Assignment> assigned;
};

bool isConflict(int courseIdx, int slot, int room, const vector<Course>& courses,
                const vector<Assignment>& assigned) {
    for (int prev = 0; prev < (int)assigned.size(); prev++) {
        if (assigned[prev].slot == slot) {
            if (assigned[prev].room == room) return true; // Same classroom at same time
            if (courses[prev].faculty == courses[courseIdx].faculty) return true; // Faculty clash
            if (courses[prev].group == courses[courseIdx].group) return true;     // Group clash
        }
    }
    return false;
}

int main() {
    cout << "====================================================\n";
    cout << " Q61: College Timetable Generator (BFS Search)\n";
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

    // BFS over partial timetable states
    queue<SearchState> q;
    q.push({0, {}});

    int statesExplored = 0;
    bool found = false;
    vector<Assignment> solution;

    while (!q.empty()) {
        SearchState cur = q.front();
        q.pop();
        statesExplored++;

        if (cur.nextCourse == (int)courses.size()) {
            solution = cur.assigned;
            found = true;
            break;
        }

        int cIdx = cur.nextCourse;
        for (int s = 0; s < numSlots; s++) {
            for (int r = 0; r < numRooms; r++) {
                if (!isConflict(cIdx, s, r, courses, cur.assigned)) {
                    SearchState nxt = cur;
                    nxt.nextCourse = cIdx + 1;
                    nxt.assigned.push_back({s, r});
                    q.push(nxt);
                }
            }
        }
    }

    cout << "\n--- BFS Timetable Search Result ---\n";
    cout << "States Explored : " << statesExplored << "\n";
    cout << "Valid Timetable : " << (found ? "YES" : "NO") << "\n\n";

    if (found) {
        for (size_t i = 0; i < courses.size(); i++) {
            cout << "  Course " << courses[i].code << " (" << courses[i].faculty << ", "
                 << courses[i].group << ") -> Slot " << (solution[i].slot + 1)
                 << ", Classroom R" << (solution[i].room + 1) << "\n";
        }
    } else {
        cout << "No valid timetable found with " << numSlots << " slots and " << numRooms << " classrooms.\n";
    }

    return 0;
}
