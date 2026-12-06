/*
 * Problem 10: Smart Home Assistant using Goal Stack Planning (GSP)
 * Description:
 *   Prepares a house for a resident's arrival with required goal conditions:
 *     - Lights must be switched ON
 *     - Air conditioning must be switched ON
 *     - Main door must be unlocked
 *     - Curtains must be opened
 *   Implements Goal Stack Planning with STRIPS operators and outputs the
 *   ordered sequence of actions.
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

struct StackItem {
    bool isAction;
    string label;
    int actionIdx;
};

bool containsFact(const vector<string>& state, const string& f) {
    return find(state.begin(), state.end(), f) != state.end();
}

void executeAction(vector<string>& state, const Action& act) {
    for (size_t i = 0; i < act.delList.size(); i++) {
        vector<string>::iterator it = find(state.begin(), state.end(), act.delList[i]);
        if (it != state.end()) state.erase(it);
    }
    for (size_t i = 0; i < act.addList.size(); i++) {
        if (!containsFact(state, act.addList[i])) state.push_back(act.addList[i]);
    }
}

int main() {
    cout << "====================================================\n";
    cout << " Q10: Smart Home Arrival Prep (Goal Stack Planning)\n";
    cout << "====================================================\n";
    cout << "1. All systems initially OFF/Locked/Closed\n";
    cout << "2. Custom initial smart-home state\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    int lightsOn = 0, acOn = 0, doorUnlocked = 0, curtainsOpen = 0;
    if (choice == 2) {
        cout << "Are Lights already ON? (1=Yes, 0=No): "; cin >> lightsOn;
        cout << "Is AC already ON? (1=Yes, 0=No): "; cin >> acOn;
        cout << "Is Main Door already UNLOCKED? (1=Yes, 0=No): "; cin >> doorUnlocked;
        cout << "Are Curtains already OPEN? (1=Yes, 0=No): "; cin >> curtainsOpen;
    }

    vector<string> state;
    state.push_back("Power(Available)");
    state.push_back("Resident(Verified)");
    state.push_back(lightsOn ? "Lights(ON)" : "Lights(OFF)");
    state.push_back(acOn ? "AC(ON)" : "AC(OFF)");
    state.push_back(doorUnlocked ? "Door(Unlocked)" : "Door(Locked)");
    state.push_back(curtainsOpen ? "Curtains(Open)" : "Curtains(Closed)");

    vector<string> goals = {
        "Lights(ON)",
        "AC(ON)",
        "Door(Unlocked)",
        "Curtains(Open)"
    };

    vector<Action> actions = {
        {"SwitchOnLights()", {"Power(Available)", "Lights(OFF)"}, {"Lights(ON)"}, {"Lights(OFF)"}},
        {"SwitchOnAC()", {"Power(Available)", "AC(OFF)"}, {"AC(ON)"}, {"AC(OFF)"}},
        {"UnlockMainDoor()", {"Power(Available)", "Resident(Verified)", "Door(Locked)"}, {"Door(Unlocked)"}, {"Door(Locked)"}},
        {"OpenCurtains()", {"Power(Available)", "Curtains(Closed)"}, {"Curtains(Open)"}, {"Curtains(Closed)"}}
    };

    cout << "\nInitial State:\n  ";
    for (size_t i = 0; i < state.size(); i++) cout << state[i] << " ";
    cout << "\n\n--- Goal Stack Trace ---\n";

    stack<StackItem> gs;
    for (int i = (int)goals.size() - 1; i >= 0; i--) {
        gs.push({false, goals[i], -1});
    }

    vector<string> plan;
    int step = 0;
    while (!gs.empty()) {
        step++;
        StackItem top = gs.top();
        gs.pop();

        if (top.isAction) {
            const Action& act = actions[top.actionIdx];
            cout << "Step " << step << ": Execute -> " << act.name << "\n";
            executeAction(state, act);
            plan.push_back(act.name);
        } else {
            if (containsFact(state, top.label)) {
                cout << "Step " << step << ": Satisfied -> " << top.label << "\n";
            } else {
                cout << "Step " << step << ": Expand goal -> " << top.label << "\n";
                for (size_t i = 0; i < actions.size(); i++) {
                    if (containsFact(actions[i].addList, top.label)) {
                        gs.push({true, actions[i].name, (int)i});
                        for (int p = (int)actions[i].preconditions.size() - 1; p >= 0; p--) {
                            gs.push({false, actions[i].preconditions[p], -1});
                        }
                        break;
                    }
                }
            }
        }
    }

    cout << "\n=== Smart Home Preparation Plan ===\n";
    if (plan.empty()) {
        cout << "House is already fully prepared! No actions needed.\n";
    } else {
        for (size_t i = 0; i < plan.size(); i++) {
            cout << i + 1 << ". " << plan[i] << "\n";
        }
    }

    cout << "\nFinal State:\n  ";
    for (size_t i = 0; i < state.size(); i++) cout << state[i] << " ";
    cout << "\n";

    return 0;
}
