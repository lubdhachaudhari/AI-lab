/*
 * Problem 15: Classroom Allocation System using CSP
 * Description:
 *   Models courses as variables and available classrooms as domains.
 *   Constraints:
 *     1) Classroom seating capacity >= course student strength.
 *     2) No classroom is allocated to more than one course simultaneously.
 *   Note on built-in scenario:
 *     5 classrooms and 6 simultaneous courses cannot all be assigned uniquely
 *     (by the pigeonhole principle), so the CSP solver accurately detects and
 *     reports that no valid allocation exists. Custom mode also lets you test
 *     any number of rooms and courses (e.g., 6 rooms, 6 courses).
 */

#include <iostream>
#include <vector>
#include <string>

using namespace std;

bool backtrackClassroom(int courseIdx, int numCourses, int numRooms,
                        const vector<int>& courseSize, const vector<int>& roomCap,
                        vector<int>& assignment, vector<bool>& roomUsed) {
    if (courseIdx == numCourses) return true;

    for (int r = 0; r < numRooms; r++) {
        // Check capacity and all-different constraints
        if (!roomUsed[r] && roomCap[r] >= courseSize[courseIdx]) {
            roomUsed[r] = true;
            assignment[courseIdx] = r;
            if (backtrackClassroom(courseIdx + 1, numCourses, numRooms, courseSize, roomCap, assignment, roomUsed)) {
                return true;
            }
            assignment[courseIdx] = -1;
            roomUsed[r] = false;
        }
    }
    return false;
}

int main() {
    cout << "====================================================\n";
    cout << " Q15: Classroom Allocation System (CSP)\n";
    cout << "====================================================\n";
    cout << "1. Run exact problem scenario (5 classrooms, 6 simultaneous courses)\n";
    cout << "2. Run solvable sample (5 classrooms, 5 simultaneous courses)\n";
    cout << "3. Enter custom classrooms and courses\n";
    cout << "Enter choice (1, 2, or 3): ";

    int choice;
    while (!(cin >> choice) || choice < 1 || choice > 3) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1, 2, or 3: ";
    }

    int numRooms = 0, numCourses = 0;
    vector<string> roomNames, courseNames;
    vector<int> roomCap, courseSize;

    if (choice == 1) {
        numRooms = 5;
        roomNames = {"Room_101", "Room_102", "Room_103", "Room_104", "Room_105"};
        roomCap   = {40, 50, 60, 70, 80};

        numCourses = 6;
        courseNames = {"CS101", "CS102", "CS103", "CS104", "CS105", "CS106"};
        courseSize  = {35, 45, 55, 65, 75, 30};
    } else if (choice == 2) {
        numRooms = 5;
        roomNames = {"Room_101", "Room_102", "Room_103", "Room_104", "Room_105"};
        roomCap   = {40, 50, 60, 70, 80};

        numCourses = 5;
        courseNames = {"CS101", "CS102", "CS103", "CS104", "CS105"};
        courseSize  = {35, 45, 55, 65, 75};
    } else {
        cout << "Enter number of classrooms: ";
        while (!(cin >> numRooms) || numRooms < 1) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input: ";
        }
        roomNames.resize(numRooms);
        roomCap.resize(numRooms);
        for (int i = 0; i < numRooms; i++) {
            cout << "Classroom " << i + 1 << " name and seating capacity: ";
            cin >> roomNames[i] >> roomCap[i];
        }

        cout << "Enter number of simultaneous courses: ";
        while (!(cin >> numCourses) || numCourses < 1) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input: ";
        }
        courseNames.resize(numCourses);
        courseSize.resize(numCourses);
        for (int i = 0; i < numCourses; i++) {
            cout << "Course " << i + 1 << " name and student strength: ";
            cin >> courseNames[i] >> courseSize[i];
        }
    }

    vector<int> assignment(numCourses, -1);
    vector<bool> roomUsed(numRooms, false);
    bool solved = backtrackClassroom(0, numCourses, numRooms, courseSize, roomCap, assignment, roomUsed);

    cout << "\n--- CSP Classroom Allocation Result ---\n";
    cout << "Valid Solution Found: " << (solved ? "YES" : "NO") << "\n";
    if (solved) {
        for (int i = 0; i < numCourses; i++) {
            int r = assignment[i];
            cout << "  " << courseNames[i] << " (" << courseSize[i] << " students) -> "
                 << roomNames[r] << " (capacity " << roomCap[r] << ")\n";
        }
    } else {
        cout << "Reason: Constraints cannot be satisfied (" << numCourses
             << " simultaneous courses with " << numRooms
             << " unique classrooms / capacity limits).\n";
    }

    return 0;
}
