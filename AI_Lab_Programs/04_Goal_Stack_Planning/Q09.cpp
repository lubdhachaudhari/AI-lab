/*
 * Problem 9: Automated Warehouse Robot using Goal Stack Planning (GSP)
 * Description:
 *   An automated warehouse robot must collect a package from Storage Area A,
 *   move it to the loading area, and place it on a delivery vehicle.
 *   Implements Goal Stack Planning with STRIPS-style operators (preconditions,
 *   add list, delete list), explicit goal stack tracing, and final plan output.
 */

#include <iostream>
#include <vector>
#include <string>
#include <stack>
#include <algorithm>

using namespace std;

struct Action {
    string name;
    vector<string> preconditions;
    vector<string> addList;
    vector<string> delList;
};

struct StackEntry {
    bool isAction;
    string text;
    int actionIndex;
};

bool hasFact(const vector<string>& state, const string& fact) {
    return find(state.begin(), state.end(), fact) != state.end();
}

void applyAction(vector<string>& state, const Action& act) {
    for (size_t i = 0; i < act.delList.size(); i++) {
        vector<string>::iterator it = find(state.begin(), state.end(), act.delList[i]);
        if (it != state.end()) state.erase(it);
    }
    for (size_t i = 0; i < act.addList.size(); i++) {
        if (!hasFact(state, act.addList[i])) {
            state.push_back(act.addList[i]);
        }
    }
}

int main() {
    cout << "====================================================\n";
    cout << " Q09: Warehouse Robot (Goal Stack Planning)\n";
    cout << "====================================================\n";
    cout << "1. Run standard scenario (Robot starts at Dock)\n";
    cout << "2. Choose starting location (0=Dock, 1=Storage_A, 2=Loading_Area)\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    string startLoc = "At(Robot,Dock)";
    if (choice == 2) {
        int loc;
        cout << "Enter start location (0=Dock, 1=Storage_A, 2=Loading_Area): ";
        while (!(cin >> loc) || loc < 0 || loc > 2) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input: ";
        }
        if (loc == 1) startLoc = "At(Robot,Storage_A)";
        else if (loc == 2) startLoc = "At(Robot,Loading_Area)";
    }

    // Initial state
    vector<string> state = {
        startLoc,
        "At(Package,Storage_A)",
        "Empty(Robot)",
        "At(Vehicle,Loading_Area)"
    };

    // Goal predicates
    vector<string> goals = {
        "On(Package,Vehicle)"
    };

    // STRIPS-style operators
    vector<Action> actions = {
        {
            "Move(Robot,Dock,Storage_A)",
            {"At(Robot,Dock)"},
            {"At(Robot,Storage_A)"},
            {"At(Robot,Dock)"}
        },
        {
            "Move(Robot,Loading_Area,Storage_A)",
            {"At(Robot,Loading_Area)"},
            {"At(Robot,Storage_A)"},
            {"At(Robot,Loading_Area)"}
        },
        {
            "PickUp(Robot,Package,Storage_A)",
            {"At(Robot,Storage_A)", "At(Package,Storage_A)", "Empty(Robot)"},
            {"Holding(Robot,Package)"},
            {"At(Package,Storage_A)", "Empty(Robot)"}
        },
        {
            "Move(Robot,Storage_A,Loading_Area)",
            {"At(Robot,Storage_A)"},
            {"At(Robot,Loading_Area)"},
            {"At(Robot,Storage_A)"}
        },
        {
            "PlaceOnVehicle(Robot,Package,Vehicle)",
            {"At(Robot,Loading_Area)", "Holding(Robot,Package)", "At(Vehicle,Loading_Area)"},
            {"On(Package,Vehicle)", "Empty(Robot)"},
            {"Holding(Robot,Package)"}
        }
    };

    cout << "\nInitial State:\n  ";
    for (size_t i = 0; i < state.size(); i++) cout << state[i] << " ";
    cout << "\nGoal State:\n  ";
    for (size_t i = 0; i < goals.size(); i++) cout << goals[i] << " ";
    cout << "\n\n--- Goal Stack Planning Trace ---\n";

    stack<StackEntry> gs;
    for (int i = (int)goals.size() - 1; i >= 0; i--) {
        gs.push({false, goals[i], -1});
    }

    vector<string> plan;
    int steps = 0;
    const int MAX_STEPS = 100;

    while (!gs.empty() && steps < MAX_STEPS) {
        steps++;
        StackEntry top = gs.top();
        gs.pop();

        if (top.isAction) {
            const Action& act = actions[top.actionIndex];
            bool ok = true;
            for (size_t i = 0; i < act.preconditions.size(); i++) {
                if (!hasFact(state, act.preconditions[i])) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                cout << "Step " << steps << ": Execute Action -> " << act.name << "\n";
                applyAction(state, act);
                plan.push_back(act.name);
            } else {
                cout << "Step " << steps << ": Re-pushing Action (preconditions missing) -> " << act.name << "\n";
                gs.push(top);
                for (int i = (int)act.preconditions.size() - 1; i >= 0; i--) {
                    if (!hasFact(state, act.preconditions[i])) {
                        gs.push({false, act.preconditions[i], -1});
                    }
                }
            }
        } else {
            if (hasFact(state, top.text)) {
                cout << "Step " << steps << ": Goal satisfied -> " << top.text << "\n";
            } else {
                cout << "Step " << steps << ": Subgoal needed -> " << top.text << "\n";
                // Find an action whose addList achieves top.text and whose preconditions can be satisfied
                int chosen = -1;
                for (size_t i = 0; i < actions.size(); i++) {
                    if (hasFact(actions[i].addList, top.text)) {
                        chosen = (int)i;
                        // Prefer action whose precondition is already in state
                        bool preInState = true;
                        for (size_t p = 0; p < actions[i].preconditions.size(); p++) {
                            if (!hasFact(state, actions[i].preconditions[p])) {
                                preInState = false;
                                break;
                            }
                        }
                        if (preInState) break;
                    }
                }
                if (chosen == -1) {
                    cout << "Planning failed: No action achieves " << top.text << "\n";
                    return 1;
                }
                cout << "         Push Action -> " << actions[chosen].name << "\n";
                gs.push({true, actions[chosen].name, chosen});
                for (int p = (int)actions[chosen].preconditions.size() - 1; p >= 0; p--) {
                    gs.push({false, actions[chosen].preconditions[p], -1});
                }
            }
        }
    }

    cout << "\n=== Final Generated Plan ===\n";
    for (size_t i = 0; i < plan.size(); i++) {
        cout << i + 1 << ". " << plan[i] << "\n";
    }

    cout << "\nFinal World State:\n  ";
    for (size_t i = 0; i < state.size(); i++) cout << state[i] << " ";
    cout << "\n";

    return 0;
}
