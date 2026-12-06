// Q09: Warehouse Robot using Goal Stack Planning (GSP)
#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

struct Op { string name; vector<string> pre, add, del; };
bool has(const vector<string>& s, const string& f) { return find(s.begin(), s.end(), f) != s.end(); }

int main() {
    string startLoc = "At(Robot,Dock)";
    int opt;
    cout << "Robot start (1=Dock, 2=StorageA): ";
    if (cin >> opt && opt == 2) startLoc = "At(Robot,StorageA)";

    vector<string> state = {startLoc, "At(Pkg,StorageA)", "Empty(Robot)", "At(Veh,Loading)"};
    vector<Op> ops = {
        {"Move(Dock,StorageA)", {"At(Robot,Dock)"}, {"At(Robot,StorageA)"}, {"At(Robot,Dock)"}},
        {"PickUp(Pkg)", {"At(Robot,StorageA)","At(Pkg,StorageA)","Empty(Robot)"}, {"Holding(Pkg)"}, {"At(Pkg,StorageA)","Empty(Robot)"}},
        {"Move(StorageA,Loading)", {"At(Robot,StorageA)"}, {"At(Robot,Loading)"}, {"At(Robot,StorageA)"}},
        {"PlaceOnVehicle(Pkg)", {"At(Robot,Loading)","Holding(Pkg)","At(Veh,Loading)"}, {"On(Pkg,Veh)","Empty(Robot)"}, {"Holding(Pkg)"}}
    };

    stack<pair<bool, string>> gs; // {isAction, name}
    gs.push({false, "On(Pkg,Veh)"});
    vector<string> plan;

    while (!gs.empty()) {
        auto top = gs.top(); gs.pop();
        if (top.first) {
            for (auto& op : ops) if (op.name == top.second) {
                for (auto& d : op.del) { auto it = find(state.begin(), state.end(), d); if (it != state.end()) state.erase(it); }
                for (auto& a : op.add) if (!has(state, a)) state.push_back(a);
                plan.push_back(op.name);
                cout << "Execute: " << op.name << "\n";
            }
        } else if (!has(state, top.second)) {
            for (auto& op : ops) if (has(op.add, top.second)) {
                gs.push({true, op.name});
                for (int i = (int)op.pre.size() - 1; i >= 0; i--) gs.push({false, op.pre[i]});
                break;
            }
        }
    }
    cout << "\nPlan:\n";
    for (size_t i = 0; i < plan.size(); i++) cout << i + 1 << ". " << plan[i] << "\n";
    return 0;
}
