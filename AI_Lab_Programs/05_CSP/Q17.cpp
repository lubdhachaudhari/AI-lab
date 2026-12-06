/*
 * Problem 17: Map Coloring using CSP (7 Neighboring States, 4 Colors)
 * Description:
 *   Colors a map of 7 neighboring states using 4 colors (Red, Green, Blue, Yellow)
 *   such that no two adjacent states share the same color.
 *   Uses CSP backtracking and displays each state's assigned color.
 */

#include <iostream>
#include <vector>
#include <string>

using namespace std;

const string COLORS[4] = {"Red", "Green", "Blue", "Yellow"};

bool isSafeColor(int state, int color, const vector<int>& assign, const vector<vector<int>>& adj) {
    for (size_t i = 0; i < adj[state].size(); i++) {
        int neighbor = adj[state][i];
        if (assign[neighbor] == color) return false;
    }
    return true;
}

bool solveMapColoring(int state, int n, vector<int>& assign, const vector<vector<int>>& adj) {
    if (state == n) return true;

    for (int c = 0; c < 4; c++) {
        if (isSafeColor(state, c, assign, adj)) {
            assign[state] = c;
            if (solveMapColoring(state + 1, n, assign, adj)) return true;
            assign[state] = -1;
        }
    }
    return false;
}

int main() {
    cout << "====================================================\n";
    cout << " Q17: Map Coloring (7 States, 4 Colors - CSP)\n";
    cout << "====================================================\n";
    cout << "1. Use built-in 7-state map\n";
    cout << "2. Enter custom adjacency for 7 states\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    const int N = 7;
    vector<string> states = {
        "State_1(WA)", "State_2(NT)", "State_3(SA)",
        "State_4(QLD)", "State_5(NSW)", "State_6(VIC)", "State_7(TAS)"
    };
    vector<vector<int>> adj(N);

    if (choice == 1) {
        auto addBorder = [&](int u, int v) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        };
        addBorder(0, 1);
        addBorder(0, 2);
        addBorder(1, 2);
        addBorder(1, 3);
        addBorder(2, 3);
        addBorder(2, 4);
        addBorder(2, 5);
        addBorder(3, 4);
        addBorder(4, 5);
        addBorder(5, 6);
    } else {
        cout << "States (0 to 6):\n";
        for (int i = 0; i < N; i++) cout << "  " << i << ": " << states[i] << "\n";
        int e;
        cout << "Enter number of shared borders: ";
        cin >> e;
        for (int i = 0; i < e; i++) {
            int u, v;
            cout << "Border " << i + 1 << " (u v): ";
            cin >> u >> v;
            if (u < 0 || u >= N || v < 0 || v >= N || u == v) {
                cout << "Invalid indices. Re-enter.\n";
                i--;
                continue;
            }
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
    }

    vector<int> assign(N, -1);
    bool solved = solveMapColoring(0, N, assign, adj);

    cout << "\n--- CSP Map Coloring Result ---\n";
    cout << "Valid Solution Found: " << (solved ? "YES" : "NO") << "\n";
    if (solved) {
        for (int i = 0; i < N; i++) {
            cout << "  " << states[i] << " -> " << COLORS[assign[i]] << "\n";
        }
    }

    return 0;
}
