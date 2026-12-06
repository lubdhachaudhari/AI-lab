/*
 * Problem 31: Communication Network Routing using Genetic Algorithm
 * Description:
 *   10 routers interconnected with weighted transmission links.
 *   Each chromosome represents a valid connected path from Source to Destination.
 *   Applies random valid-walk initialization, common-node crossover, and
 *   path-repair mutation to identify the minimum-cost route.
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int N_ROUTERS = 10;

// Build a random simple valid path from src to dst
vector<int> randomValidPath(int src, int dst, const int cost[N_ROUTERS][N_ROUTERS]) {
    for (int attempt = 0; attempt < 50; attempt++) {
        vector<int> path = {src};
        vector<bool> vis(N_ROUTERS, false);
        vis[src] = true;
        int curr = src;

        while (curr != dst) {
            vector<int> nbrs;
            for (int nxt = 0; nxt < N_ROUTERS; nxt++) {
                if (cost[curr][nxt] > 0 && !vis[nxt]) nbrs.push_back(nxt);
            }
            if (nbrs.empty()) break;
            int pick = nbrs[rand() % nbrs.size()];
            path.push_back(pick);
            vis[pick] = true;
            curr = pick;
        }
        if (curr == dst) return path;
    }
    return {src, dst}; // fallback
}

int pathCost(const vector<int>& path, const int cost[N_ROUTERS][N_ROUTERS]) {
    int total = 0;
    for (size_t i = 0; i + 1 < path.size(); i++) {
        int c = cost[path[i]][path[i + 1]];
        if (c <= 0) return 100000;
        total += c;
    }
    return total;
}

// Crossover at a common intermediate router, removing loops
vector<int> pathCrossover(const vector<int>& p1, const vector<int>& p2) {
    vector<pair<int, int>> common;
    for (size_t i = 1; i + 1 < p1.size(); i++) {
        for (size_t j = 1; j + 1 < p2.size(); j++) {
            if (p1[i] == p2[j]) common.push_back({(int)i, (int)j});
        }
    }
    if (common.empty()) return (rand() % 2 == 0) ? p1 : p2;

    pair<int, int> pick = common[rand() % common.size()];
    vector<int> child;
    for (int i = 0; i <= pick.first; i++) child.push_back(p1[i]);
    for (size_t j = pick.second + 1; j < p2.size(); j++) {
        if (find(child.begin(), child.end(), p2[j]) == child.end()) {
            child.push_back(p2[j]);
        } else {
            return p1; // avoid cycle
        }
    }
    return child;
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q31: Network Routing Optimization (Genetic Alg.)\n";
    cout << "====================================================\n";

    int cost[N_ROUTERS][N_ROUTERS] = {0};
    auto addLink = [&](int u, int v, int w) { cost[u][v] = cost[v][u] = w; };
    addLink(0, 1, 4); addLink(0, 2, 3); addLink(0, 3, 7);
    addLink(1, 4, 5); addLink(1, 5, 8);
    addLink(2, 4, 6); addLink(2, 6, 4);
    addLink(3, 6, 3); addLink(3, 7, 6);
    addLink(4, 8, 5); addLink(5, 8, 2); addLink(5, 9, 7);
    addLink(6, 7, 2); addLink(6, 8, 6);
    addLink(7, 9, 5); addLink(8, 9, 3);

    int src = 0, dst = 9;
    cout << "1. Use default Source=R0 and Destination=R9\n";
    cout << "2. Enter custom Source and Destination (0-9)\n";
    cout << "Enter choice (1 or 2): ";

    int choice;
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }
    if (choice == 2) {
        cout << "Enter Source (0-9) and Destination (0-9): ";
        while (!(cin >> src >> dst) || src < 0 || src >= N_ROUTERS || dst < 0 || dst >= N_ROUTERS || src == dst) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid routers. Re-enter distinct indices (0-9): ";
        }
    }

    const int POP_SIZE = 40;
    const int GENERATIONS = 50;
    vector<vector<int>> pop(POP_SIZE);
    for (int i = 0; i < POP_SIZE; i++) pop[i] = randomValidPath(src, dst, cost);

    vector<int> initBest = pop[0];
    int initCost = pathCost(pop[0], cost);
    for (int i = 1; i < POP_SIZE; i++) {
        int c = pathCost(pop[i], cost);
        if (c < initCost) { initCost = c; initBest = pop[i]; }
    }

    cout << "\nInitial Best Path: ";
    for (size_t i = 0; i < initBest.size(); i++) {
        cout << "R" << initBest[i] << (i + 1 < initBest.size() ? " -> " : "");
    }
    cout << " (Cost = " << initCost << ")\n\n";

    vector<int> bestPath = initBest;
    int bestCost = initCost;

    cout << "--- GA Generation Progress ---\n";
    for (int gen = 1; gen <= GENERATIONS; gen++) {
        vector<int> costs(POP_SIZE);
        for (int i = 0; i < POP_SIZE; i++) {
            costs[i] = pathCost(pop[i], cost);
            if (costs[i] < bestCost) { bestCost = costs[i]; bestPath = pop[i]; }
        }
        if (gen == 1 || gen % 10 == 0 || gen == GENERATIONS) {
            cout << "Gen " << setw(2) << gen << " | Best Cost: " << bestCost
                 << " | Fitness: " << fixed << setprecision(4) << (100.0 / bestCost) << "\n";
        }

        vector<vector<int>> nextPop;
        nextPop.push_back(bestPath);
        while ((int)nextPop.size() < POP_SIZE) {
            int p1 = rand() % POP_SIZE, p2 = rand() % POP_SIZE;
            for (int k = 0; k < 2; k++) {
                int c1 = rand() % POP_SIZE, c2 = rand() % POP_SIZE;
                if (costs[c1] < costs[p1]) p1 = c1;
                if (costs[c2] < costs[p2]) p2 = c2;
            }
            vector<int> child = pathCrossover(pop[p1], pop[p2]);
            if ((double)rand() / RAND_MAX < 0.25 && child.size() > 2) {
                int cut = 1 + rand() % (child.size() - 2);
                vector<int> tail = randomValidPath(child[cut], dst, cost);
                vector<int> mutated(child.begin(), child.begin() + cut);
                bool valid = true;
                for (size_t t = 0; t < tail.size(); t++) {
                    if (find(mutated.begin(), mutated.end(), tail[t]) != mutated.end()) {
                        valid = false;
                        break;
                    }
                    mutated.push_back(tail[t]);
                }
                if (valid && pathCost(mutated, cost) < 100000) child = mutated;
            }
            nextPop.push_back(child);
        }
        pop = nextPop;
    }

    cout << "\n=== Optimized Network Routing Path ===\n";
    cout << "Route: ";
    for (size_t i = 0; i < bestPath.size(); i++) {
        cout << "R" << bestPath[i] << (i + 1 < bestPath.size() ? " -> " : "");
    }
    cout << "\nMinimum Total Routing Cost: " << bestCost << "\n";

    return 0;
}
