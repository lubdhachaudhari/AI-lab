/*
 * Problem 45: Computer Network Routing using PSO
 * Description:
 *   10 routers connected by links having transmission cost and delay.
 *   Uses priority-based particle encoding: each particle stores continuous
 *   priorities for the 10 routers. Decoding starts at Source and repeatedly
 *   picks the highest-priority unvisited valid neighbor until Destination is reached.
 *   Minimizes combined transmission cost + delay.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const int N_R = 10;

double rand01() { return (double)rand() / RAND_MAX; }

double decodePath(const vector<double>& prio, int src, int dst,
                  const int linkCost[N_R][N_R], const int linkDelay[N_R][N_R],
                  vector<int>& outPath, int& totCost, int& totDelay) {
    outPath.clear();
    vector<bool> vis(N_R, false);
    int curr = src;
    outPath.push_back(curr);
    vis[curr] = true;
    totCost = 0;
    totDelay = 0;

    while (curr != dst) {
        int bestNext = -1;
        double bestPrio = -1e18;
        for (int nxt = 0; nxt < N_R; nxt++) {
            if (linkCost[curr][nxt] > 0 && !vis[nxt]) {
                // Direct destination boost or priority selection
                double score = prio[nxt] + (nxt == dst ? 0.5 : 0.0);
                if (score > bestPrio) {
                    bestPrio = score;
                    bestNext = nxt;
                }
            }
        }
        if (bestNext == -1) {
            totCost = 10000; totDelay = 10000;
            return 1e6; // Dead end penalty
        }
        totCost += linkCost[curr][bestNext];
        totDelay += linkDelay[curr][bestNext];
        curr = bestNext;
        vis[curr] = true;
        outPath.push_back(curr);
    }
    return (double)totCost + 0.5 * totDelay;
}

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q45: Computer Network Routing (PSO)\n";
    cout << "====================================================\n";

    int linkCost[N_R][N_R] = {0}, linkDelay[N_R][N_R] = {0};
    auto addLink = [&](int u, int v, int c, int d) {
        linkCost[u][v] = linkCost[v][u] = c;
        linkDelay[u][v] = linkDelay[v][u] = d;
    };
    addLink(0, 1, 4, 5);  addLink(0, 2, 3, 8);  addLink(0, 3, 7, 4);
    addLink(1, 4, 5, 6);  addLink(1, 5, 8, 5);
    addLink(2, 4, 6, 4);  addLink(2, 6, 4, 7);
    addLink(3, 6, 3, 5);  addLink(3, 7, 6, 6);
    addLink(4, 8, 5, 4);  addLink(5, 8, 2, 6);  addLink(5, 9, 7, 5);
    addLink(6, 7, 2, 3);  addLink(6, 8, 6, 4);
    addLink(7, 9, 5, 4);  addLink(8, 9, 3, 3);

    int src = 0, dst = 9;
    cout << "1. Use default Source=R0, Destination=R9\n";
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
        while (!(cin >> src >> dst) || src < 0 || src >= N_R || dst < 0 || dst >= N_R || src == dst) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid routers: ";
        }
    }

    const int SWARM = 35, MAX_ITER = 50;
    vector<vector<double>> pos(SWARM, vector<double>(N_R));
    vector<vector<double>> vel(SWARM, vector<double>(N_R));
    vector<vector<double>> pBest(SWARM, vector<double>(N_R));
    vector<double> pBestFit(SWARM);
    vector<double> gBest(N_R);
    double gBestFit = 1e18;
    vector<int> bestPath;
    int bestCost = 0, bestDelay = 0;

    for (int i = 0; i < SWARM; i++) {
        for (int r = 0; r < N_R; r++) {
            pos[i][r] = rand01() * 10.0;
            vel[i][r] = (rand01() * 2.0 - 1.0) * 2.0;
            pBest[i][r] = pos[i][r];
        }
        vector<int> p; int c = 0, dl = 0;
        pBestFit[i] = decodePath(pos[i], src, dst, linkCost, linkDelay, p, c, dl);
        if (pBestFit[i] < gBestFit) {
            gBestFit = pBestFit[i]; gBest = pos[i];
            bestPath = p; bestCost = c; bestDelay = dl;
        }
    }

    cout << "\nInitial gBest Fitness: " << fixed << setprecision(2) << gBestFit << "\n\n";
    for (int it = 1; it <= MAX_ITER; it++) {
        for (int i = 0; i < SWARM; i++) {
            for (int r = 0; r < N_R; r++) {
                vel[i][r] = 0.7 * vel[i][r] + 1.5 * rand01() * (pBest[i][r] - pos[i][r])
                                            + 1.5 * rand01() * (gBest[r] - pos[i][r]);
                pos[i][r] += vel[i][r];
                if (pos[i][r] < 0.0) pos[i][r] = 0.0;
                if (pos[i][r] > 10.0) pos[i][r] = 10.0;
            }
            vector<int> p; int c = 0, dl = 0;
            double fit = decodePath(pos[i], src, dst, linkCost, linkDelay, p, c, dl);
            if (fit < pBestFit[i]) {
                pBestFit[i] = fit; pBest[i] = pos[i];
                if (fit < gBestFit) {
                    gBestFit = fit; gBest = pos[i];
                    bestPath = p; bestCost = c; bestDelay = dl;
                }
            }
        }
        if (it == 1 || it % 10 == 0 || it == MAX_ITER) {
            cout << "Iter " << setw(2) << it << " | gBest Weighted Cost: " << fixed << setprecision(2) << gBestFit << "\n";
        }
    }

    cout << "\n=== Optimized Network Path (PSO gBest) ===\n";
    cout << "Route: ";
    for (size_t i = 0; i < bestPath.size(); i++) {
        cout << "R" << bestPath[i] << (i + 1 < bestPath.size() ? " -> " : "");
    }
    cout << "\nTransmission Cost : " << bestCost << "\n";
    cout << "Total Delay       : " << bestDelay << " ms\n";
    cout << "Combined Objective: " << gBestFit << "\n";

    return 0;
}
