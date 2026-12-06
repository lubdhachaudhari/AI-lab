// Q12: University Technical Symposium using Partial Order Planning (POP)
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

struct Step { string name; vector<string> pre, eff; };

int main() {
    int dummy; cout << "Press 1 to generate Technical Symposium POP Plan: "; cin >> dummy;
    vector<Step> steps = {
        {"Start", {}, {"BudgetOK", "TeamReady"}},
        {"BookVenue", {"BudgetOK"}, {"VenueBooked"}},
        {"ConfirmSpeakers", {"TeamReady"}, {"SpeakersOK"}},
        {"DistributeInvites", {"VenueBooked", "SpeakersOK"}, {"InvitesSent"}},
        {"InstallEquipment", {"VenueBooked"}, {"EquipReady"}},
        {"FinalPreparation", {"InvitesSent", "EquipReady"}, {"EventReady"}},
        {"Finish", {"EventReady"}, {}}
    };

    int n = steps.size();
    vector<bool> used(n, false); used[0] = used[n-1] = true;
    vector<vector<bool>> ord(n, vector<bool>(n, false)); ord[0][n-1] = true;
    queue<pair<int, string>> open;
    open.push({n-1, "EventReady"});

    while (!open.empty()) {
        int cons = open.front().first; string cond = open.front().second; open.pop();
        for (int p = 0; p < n; p++) {
            if (find(steps[p].eff.begin(), steps[p].eff.end(), cond) != steps[p].eff.end()) {
                if (!used[p]) {
                    used[p] = true; ord[0][p] = true; ord[p][n-1] = true;
                    for (auto& pr : steps[p].pre) open.push({p, pr});
                }
                ord[p][cons] = true;
                cout << "Causal Link: " << steps[p].name << " --[" << cond << "]--> " << steps[cons].name << "\n";
                break;
            }
        }
    }

    // Topological sort for linearized execution plan
    vector<int> indeg(n, 0);
    for (int u = 0; u < n; u++) for (int v = 0; v < n; v++) if (ord[u][v]) indeg[v]++;
    queue<int> q; for (int i = 0; i < n; i++) if (indeg[i] == 0) q.push(i);
    cout << "\nExecution Plan:\n";
    int k = 1;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (u != 0 && u != n-1) cout << k++ << ". " << steps[u].name << "\n";
        for (int v = 0; v < n; v++) if (ord[u][v] && --indeg[v] == 0) q.push(v);
    }
    return 0;
}
