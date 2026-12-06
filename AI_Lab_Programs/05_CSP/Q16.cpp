/*
 * Problem 16: Hospital Employee Shift Scheduling using CSP
 * Description:
 *   Assigns employees (variables) to Morning, Afternoon, or Night shifts (domains).
 *   Constraints:
 *     1) Each employee is only assigned to a shift they are available for.
 *     2) Each shift meets its minimum required number of employees.
 */

#include <iostream>
#include <vector>
#include <string>

using namespace std;

const string SHIFT_NAMES[3] = {"Morning", "Afternoon", "Night"};

bool solveShifts(int empIdx, int numEmp, const vector<vector<bool>>& available,
                 const vector<int>& minStaff, vector<int>& assignment, vector<int>& shiftCount) {
    if (empIdx == numEmp) {
        for (int s = 0; s < 3; s++) {
            if (shiftCount[s] < minStaff[s]) return false;
        }
        return true;
    }

    for (int s = 0; s < 3; s++) {
        if (available[empIdx][s]) {
            assignment[empIdx] = s;
            shiftCount[s]++;
            if (solveShifts(empIdx + 1, numEmp, available, minStaff, assignment, shiftCount)) {
                return true;
            }
            shiftCount[s]--;
            assignment[empIdx] = -1;
        }
    }
    return false;
}

int main() {
    cout << "====================================================\n";
    cout << " Q16: Hospital Employee Shift Scheduling (CSP)\n";
    cout << "====================================================\n";
    cout << "1. Use built-in hospital staff & availability\n";
    cout << "2. Enter custom staff availability\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    int numEmp = 6;
    vector<string> empNames;
    vector<vector<bool>> available;
    vector<int> minStaff(3, 2);

    if (choice == 1) {
        empNames = {"Dr_Alice", "Nurse_Bob", "Nurse_Clara", "Dr_David", "Nurse_Eva", "Tech_Frank"};
        // Availability: {Morning, Afternoon, Night}
        available = {
            {true,  true,  false},
            {true,  false, true},
            {false, true,  true},
            {true,  true,  true},
            {false, true,  false},
            {true,  false, true}
        };
        minStaff = {2, 2, 2};
    } else {
        cout << "Enter number of employees: ";
        while (!(cin >> numEmp) || numEmp < 1) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input: ";
        }
        empNames.resize(numEmp);
        available.assign(numEmp, vector<bool>(3, false));
        for (int i = 0; i < numEmp; i++) {
            int m, a, n;
            cout << "Employee " << i + 1 << " name and availability (Morning Afternoon Night as 0/1): ";
            cin >> empNames[i] >> m >> a >> n;
            available[i][0] = (m != 0);
            available[i][1] = (a != 0);
            available[i][2] = (n != 0);
        }
        cout << "Enter minimum employees required for Morning, Afternoon, Night: ";
        cin >> minStaff[0] >> minStaff[1] >> minStaff[2];
    }

    vector<int> assignment(numEmp, -1);
    vector<int> shiftCount(3, 0);
    bool solved = solveShifts(0, numEmp, available, minStaff, assignment, shiftCount);

    cout << "\n--- CSP Shift Schedule Result ---\n";
    cout << "Valid Solution Found: " << (solved ? "YES" : "NO") << "\n";
    if (solved) {
        for (int i = 0; i < numEmp; i++) {
            cout << "  " << empNames[i] << " -> " << SHIFT_NAMES[assignment[i]] << " Shift\n";
        }
        cout << "\nStaffing Summary:\n";
        for (int s = 0; s < 3; s++) {
            cout << "  " << SHIFT_NAMES[s] << ": " << shiftCount[s]
                 << " assigned (minimum required: " << minStaff[s] << ")\n";
        }
    } else {
        cout << "No shift schedule satisfies all availability and minimum staffing constraints.\n";
    }

    return 0;
}
