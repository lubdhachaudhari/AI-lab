// Q10: Smart Home Assistant using Goal Stack Planning (GSP)
#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

struct Op { string name; vector<string> pre, add, del; };
bool has(const vector<string>& s, const string& f) { return find(s.begin(), s.end(), f) != s.end(); }

int main() {
    vector<string> state = {"Power(ON)", "Lights(OFF)", "AC(OFF)", "Door(Locked)", "Curtains(Closed)"};
    vector<string> goals = {"Lights(ON)", "AC(ON)", "Door(Unlocked)", "Curtains(Open)"};
    vector<Op> ops = {
        {"SwitchLightsON", {"Power(ON)","Lights(OFF)"}, {"Lights(ON)"}, {"Lights(OFF)"}},
        {"SwitchACON", {"Power(ON)","AC(OFF)"}, {"AC(ON)"}, {"AC(OFF)"}},
        {"UnlockMainDoor", {"Power(ON)","Door(Locked)"}, {"Door(Unlocked)"}, {"Door(Locked)"}},
        {"OpenCurtains", {"Power(ON)","Curtains(Closed)"}, {"Curtains(Open)"}, {"Curtains(Closed)"}}
    };

    int dummy;
    cout << "Press 1 to run Smart Home GSP Planner: ";
    cin >> dummy;

    stack<pair<bool, string>> gs;
    for (int i = (int)goals.size() - 1; i >= 0; i--) gs.push({false, goals[i]});
    vector<string> plan;

    while (!gs.empty()) {
        auto top = gs.top(); gs.pop();
        if (top.first) {
            for (auto& op : ops) if (op.name == top.second) {
                for (auto& d : op.del) { auto it = find(state.begin(), state.end(), d); if (it != state.end()) state.erase(it); }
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
    cout << "Smart Home Plan:\n";
    for (size_t i = 0; i < plan.size(); i++) cout << i + 1 << ". " << plan[i] << "\n";
    return 0;
}
