/*
 * Problem 20: Logistics Delivery Assignment using CSP
 * Description:
 *   5 delivery vehicles and 10 delivery locations.
 *   Variables: 10 delivery locations.
 *   Domains: 5 delivery vehicles.
 *   Constraints:
 *     1) Vehicle carrying capacity cannot be exceeded.
 *     2) Delivery location time restrictions (Allowed time window: Morning/Afternoon)
 *        must match the vehicle's operating window.
 */

#include <iostream>
#include <vector>
#include <string>

using namespace std;

struct Vehicle {
    string name;
    int capacity;
    int availableWindow; // 0 = Morning, 1 = Afternoon, 2 = Both
};

struct DeliveryLoc {
    string name;
    int packageLoad;
    int requiredWindow; // 0 = Morning, 1 = Afternoon, 2 = Any
};

bool solveDeliveryCSP(int locIdx, const vector<DeliveryLoc>& locs, const vector<Vehicle>& vehicles,
                      vector<int>& assign, vector<int>& usedCap) {
    if (locIdx == (int)locs.size()) return true;

    for (size_t v = 0; v < vehicles.size(); v++) {
        // Check capacity constraint
        if (usedCap[v] + locs[locIdx].packageLoad > vehicles[v].capacity) continue;
        // Check time restriction constraint
        if (locs[locIdx].requiredWindow != 2 && vehicles[v].availableWindow != 2 &&
            locs[locIdx].requiredWindow != vehicles[v].availableWindow) {
            continue;
        }

        assign[locIdx] = (int)v;
        usedCap[v] += locs[locIdx].packageLoad;
        if (solveDeliveryCSP(locIdx + 1, locs, vehicles, assign, usedCap)) return true;
        usedCap[v] -= locs[locIdx].packageLoad;
        assign[locIdx] = -1;
    }
    return false;
}

int main() {
    cout << "====================================================\n";
    cout << " Q20: Logistics Delivery Assignment (CSP)\n";
    cout << "====================================================\n";
    cout << "1. Use built-in 5 vehicles and 10 delivery locations\n";
    cout << "2. Enter custom vehicle capacities for the 5 vehicles\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    vector<Vehicle> vehicles = {
        {"Van_1",   60, 0}, // Morning
        {"Van_2",   70, 1}, // Afternoon
        {"Truck_3", 90, 2}, // Both
        {"Truck_4", 80, 0}, // Morning
        {"Van_5",   65, 2}  // Both
    };

    if (choice == 2) {
        for (int i = 0; i < 5; i++) {
            cout << "Enter capacity for " << vehicles[i].name << ": ";
            while (!(cin >> vehicles[i].capacity) || vehicles[i].capacity < 0) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid capacity: ";
            }
        }
    }

    vector<DeliveryLoc> locs = {
        {"Loc_01", 20, 0}, {"Loc_02", 25, 0}, {"Loc_03", 30, 1},
        {"Loc_04", 15, 2}, {"Loc_05", 35, 0}, {"Loc_06", 20, 1},
        {"Loc_07", 25, 2}, {"Loc_08", 30, 0}, {"Loc_09", 20, 1},
        {"Loc_10", 25, 2}
    };

    vector<int> assign(locs.size(), -1);
    vector<int> usedCap(vehicles.size(), 0);
    bool solved = solveDeliveryCSP(0, locs, vehicles, assign, usedCap);

    string winName[3] = {"Morning", "Afternoon", "Any"};
    cout << "\n--- CSP Delivery Assignment Result ---\n";
    cout << "Valid Solution Found: " << (solved ? "YES" : "NO") << "\n";
    if (solved) {
        for (size_t i = 0; i < locs.size(); i++) {
            cout << "  " << locs[i].name << " (Load=" << locs[i].packageLoad
                 << ", Window=" << winName[locs[i].requiredWindow] << ") -> "
                 << vehicles[assign[i]].name << "\n";
        }
        cout << "\nVehicle Load Summary:\n";
        for (size_t v = 0; v < vehicles.size(); v++) {
            cout << "  " << vehicles[v].name << ": " << usedCap[v] << " / " << vehicles[v].capacity << "\n";
        }
    } else {
        cout << "No valid vehicle assignment satisfies all capacity and time constraints.\n";
    }

    return 0;
}
