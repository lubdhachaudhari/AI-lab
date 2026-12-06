/*
 * Problem 12: University Technical Symposium using Partial Order Planning (POP)
 * Description:
 *   Organizes a technical symposium involving:
 *     - Venue booking
 *     - Speaker confirmation
 *     - Invitation distribution
 *     - Equipment installation
 *     - Final event preparation
 *   Implements Partial Order Planning: constructs causal links and partial
 *   ordering constraints from open preconditions, then performs topological sort
 *   to produce a valid linear execution plan.
 */

#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;

struct PlanStep {
    string name;
    vector<string> preconditions;
    vector<string> effects;
};

struct CausalLink {
    int producer;
    string condition;
    int consumer;
};

bool hasStr(const vector<string>& list, const string& val) {
    return find(list.begin(), list.end(), val) != list.end();
}

int main() {
    cout << "====================================================\n";
    cout << " Q12: Technical Symposium (Partial Order Planning)\n";
    cout << "====================================================\n";
    cout << "Enter symposium name (or 1 for default 'TechSymposium'): ";
    string sympName;
    cin >> sympName;
    if (sympName == "1") sympName = "TechSymposium";

    // Define operators including Start (0) and Finish (last)
    vector<PlanStep> library = {
        {"Start", {}, {"BudgetApproved", "CommitteeReady"}},
        {"BookVenue", {"BudgetApproved"}, {"VenueBooked"}},
        {"ConfirmSpeakers", {"CommitteeReady"}, {"SpeakersConfirmed"}},
        {"DistributeInvitations", {"VenueBooked", "SpeakersConfirmed"}, {"InvitationsSent"}},
        {"InstallEquipment", {"VenueBooked"}, {"EquipmentReady"}},
        {"FinalEventPreparation", {"InvitationsSent", "EquipmentReady"}, {"EventReady"}},
        {"Finish", {"EventReady"}, {}}
    };

    int n = (int)library.size();
    int startIdx = 0;
    int finishIdx = n - 1;

    vector<bool> inPlan(n, false);
    inPlan[startIdx] = true;
    inPlan[finishIdx] = true;

    // Adjacency matrix for ordering constraints: order[u][v] = true means u < v
    vector<vector<bool>> order(n, vector<bool>(n, false));
    order[startIdx][finishIdx] = true;

    vector<CausalLink> causalLinks;

    // Open preconditions queue: pairs of (consumerStepIdx, precondition)
    queue<pair<int, string>> openPreconds;
    for (size_t i = 0; i < library[finishIdx].preconditions.size(); i++) {
        openPreconds.push({finishIdx, library[finishIdx].preconditions[i]});
    }

    cout << "\n--- Partial Order Planning Construction ---\n";
    while (!openPreconds.empty()) {
        int consumer = openPreconds.front().first;
        string cond = openPreconds.front().second;
        openPreconds.pop();

        // Find producer step that achieves 'cond'
        int producer = -1;
        for (int i = 0; i < n; i++) {
            if (hasStr(library[i].effects, cond)) {
                producer = i;
                break;
            }
        }
        if (producer == -1) {
            cout << "Error: No step achieves precondition " << cond << "\n";
            return 1;
        }

        if (!inPlan[producer]) {
            inPlan[producer] = true;
            order[startIdx][producer] = true;
            order[producer][finishIdx] = true;
            for (size_t p = 0; p < library[producer].preconditions.size(); p++) {
                openPreconds.push({producer, library[producer].preconditions[p]});
            }
        }

        // Add causal link and ordering constraint: producer < consumer
        causalLinks.push_back({producer, cond, consumer});
        order[producer][consumer] = true;
        cout << "Causal Link: " << library[producer].name << " --[" << cond << "]--> "
             << library[consumer].name << "\n";
    }

    // Display partial order constraints
    cout << "\n--- Ordering Constraints (Partial Order) ---\n";
    for (int u = 0; u < n; u++) {
        for (int v = 0; v < n; v++) {
            if (order[u][v] && u != startIdx && v != finishIdx) {
                cout << "  " << library[u].name << " < " << library[v].name << "\n";
            }
        }
    }

    // Notice concurrent tasks: ConfirmSpeakers and BookVenue have no ordering between them!
    cout << "\nParallelism Note: 'BookVenue' and 'ConfirmSpeakers' (and 'DistributeInvitations' with 'InstallEquipment') can execute concurrently.\n";

    // Topological sort (Kahn's algorithm) to produce a valid linearized execution plan
    vector<int> indeg(n, 0);
    for (int u = 0; u < n; u++) {
        if (!inPlan[u]) continue;
        for (int v = 0; v < n; v++) {
            if (inPlan[v] && order[u][v]) indeg[v]++;
        }
    }

    queue<int> q;
    for (int i = 0; i < n; i++) {
        if (inPlan[i] && indeg[i] == 0) q.push(i);
    }

    vector<int> linearPlan;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        linearPlan.push_back(u);
        for (int v = 0; v < n; v++) {
            if (inPlan[v] && order[u][v]) {
                indeg[v]--;
                if (indeg[v] == 0) q.push(v);
            }
        }
    }

    cout << "\n=== Linearized Execution Plan for " << sympName << " ===\n";
    int stepNo = 1;
    for (size_t i = 0; i < linearPlan.size(); i++) {
        int idx = linearPlan[i];
        if (idx == startIdx || idx == finishIdx) continue;
        cout << stepNo++ << ". " << library[idx].name << "\n";
    }

    return 0;
}
