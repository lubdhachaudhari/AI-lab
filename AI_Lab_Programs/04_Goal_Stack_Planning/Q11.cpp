// Q11: Hospital Patient Admission using Goal Stack Planning (GSP)
#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

struct Op { string name; vector<string> pre, add; };
bool has(const vector<string>& s, const string& f) { return find(s.begin(), s.end(), f) != s.end(); }

int main() {
    string patient;
    cout << "Enter patient name (or 1 for PatientA): ";
    cin >> patient;
    if (patient == "1") patient = "PatientA";

    vector<string> state = {"Arrived", "DoctorFree", "BedFree"};
    vector<Op> ops = {
        {"Register(" + patient + ")", {"Arrived"}, {"Registered"}},
        {"MedicalExam(" + patient + ")", {"Registered","DoctorFree"}, {"Examined"}},
        {"AllocateBed(" + patient + ")", {"Examined","BedFree"}, {"BedAllocated"}},
        {"ConfirmAdmission(" + patient + ")", {"Registered","Examined","BedAllocated"}, {"Admitted"}}
    };

    stack<pair<bool, string>> gs;
    gs.push({false, "Admitted"});
    vector<string> plan;

    while (!gs.empty()) {
        auto top = gs.top(); gs.pop();
        if (top.first) {
            for (auto& op : ops) if (op.name == top.second) {
                for (auto& a : op.add) if (!has(state, a)) state.push_back(a);
                plan.push_back(op.name);
            }
        } else if (!has(state, top.second)) {
            for (auto& op : ops) if (has(op.add, top.second)) {
                gs.push({true, op.name});
                for (int i = (int)op.pre.size() - 1; i >= 0; i--) gs.push({false, op.pre[i]});
                break;
            }
        }
    }
    cout << "Admission Sequence:\n";
    for (size_t i = 0; i < plan.size(); i++) cout << i + 1 << ". " << plan[i] << "\n";
    return 0;
}
