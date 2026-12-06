/*
 * Problem 11: Hospital Patient Admission Planning (Goal Stack Planning)
 * Description:
 *   Plans the admission of a patient through sequential medical workflow steps:
 *   registration, medical examination, bed allocation, and admission confirmation.
 *   Uses Goal Stack Planning to resolve preconditions backward from the goal
 *   and generate a valid sequence of activities.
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

struct StackNode {
    bool isAction;
    string text;
    int actionId;
};

bool hasFact(const vector<string>& state, const string& f) {
    return find(state.begin(), state.end(), f) != state.end();
}

void applyOperator(vector<string>& state, const Action& act) {
    for (size_t i = 0; i < act.delList.size(); i++) {
        vector<string>::iterator it = find(state.begin(), state.end(), act.delList[i]);
        if (it != state.end()) state.erase(it);
    }
    for (size_t i = 0; i < act.addList.size(); i++) {
        if (!hasFact(state, act.addList[i])) state.push_back(act.addList[i]);
    }
}

int main() {
    cout << "====================================================\n";
    cout << " Q11: Hospital Patient Admission (Goal Stack Plan)\n";
    cout << "====================================================\n";
    cout << "Enter patient name (or press 1 for default 'Patient_A'): ";
    string patient;
    cin >> patient;
    if (patient == "1") patient = "Patient_A";

    vector<string> state = {
        "Arrived(" + patient + ")",
        "Doctor(Available)",
        "Bed(Available)"
    };

    vector<string> goals = {
        "AdmissionConfirmed(" + patient + ")"
    };

    vector<Action> actions = {
        {
            "RegisterPatient(" + patient + ")",
            {"Arrived(" + patient + ")"},
            {"Registered(" + patient + ")"},
            {}
        },
        {
            "MedicalExamination(" + patient + ")",
            {"Registered(" + patient + ")", "Doctor(Available)"},
            {"Examined(" + patient + ")"},
            {}
        },
        {
            "AllocateBed(" + patient + ")",
            {"Examined(" + patient + ")", "Bed(Available)"},
            {"BedAllocated(" + patient + ")"},
            {"Bed(Available)"}
        },
        {
            "ConfirmAdmission(" + patient + ")",
            {"Registered(" + patient + ")", "Examined(" + patient + ")", "BedAllocated(" + patient + ")"},
            {"AdmissionConfirmed(" + patient + ")"},
            {}
        }
    };

    cout << "\nInitial State:\n  ";
    for (size_t i = 0; i < state.size(); i++) cout << state[i] << " ";
    cout << "\nGoal:\n  " << goals[0] << "\n\n--- Goal Stack Execution ---\n";

    stack<StackNode> gs;
    gs.push({false, goals[0], -1});

    vector<string> plan;
    int step = 0;
    while (!gs.empty()) {
        step++;
        StackNode top = gs.top();
        gs.pop();

        if (top.isAction) {
            const Action& act = actions[top.actionId];
            cout << "Step " << step << ": Execute Action -> " << act.name << "\n";
            applyOperator(state, act);
            plan.push_back(act.name);
        } else {
            if (hasFact(state, top.text)) {
                cout << "Step " << step << ": Precondition/Goal already true -> " << top.text << "\n";
            } else {
                cout << "Step " << step << ": Resolve Goal -> " << top.text << "\n";
                for (size_t i = 0; i < actions.size(); i++) {
                    if (hasFact(actions[i].addList, top.text)) {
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

    cout << "\n=== Valid Patient Admission Sequence ===\n";
    for (size_t i = 0; i < plan.size(); i++) {
        cout << i + 1 << ". " << plan[i] << "\n";
    }

    return 0;
}
