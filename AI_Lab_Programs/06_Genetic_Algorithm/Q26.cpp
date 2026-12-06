// Q26: Electric Vehicle Delivery Routing using Genetic Algorithm (10 EVs, 30 Customers)
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double cx[30], cy[30], dem[30];

double evalEV(const vector<int>& asg, double& energy, int& viol) {
    vector<int> routes[10];
    for (int c = 0; c < 30; c++) routes[asg[c]].push_back(c);
    energy = 0; viol = 0; double pen = 0;
    for (int v = 0; v < 10; v++) {
        double load = 0, en = 0, px = 50, py = 50;
        for (int c : routes[v]) {
            load += dem[c]; en += hypot(cx[c]-px, cy[c]-py) * 0.6; px = cx[c]; py = cy[c];
        }
        if (!routes[v].empty()) en += hypot(50-px, 50-py) * 0.6;
        energy += en;
        if (load > 80) { viol++; pen += (load - 80) * 50; }
        if (en > 180)  { viol++; pen += (en - 180) * 50; }
    }
    return 100000.0 / (1.0 + energy + pen);
}

int main() {
    srand(42);
    for (int i = 0; i < 30; i++) { cx[i]=15+(i*17)%75; cy[i]=15+(i*23)%75; dem[i]=10+(i%4)*5; }
    int gens; cout << "Enter generations (or 1 for 100): "; cin >> gens; if (gens <= 1) gens = 100;

    const int POP = 50;
    vector<vector<int>> pop(POP, vector<int>(30));
    for (auto& p : pop) for (int& v : p) v = rand() % 10;

    double bestE = 0; int bestV = 0;
    double bestF = evalEV(pop[0], bestE, bestV);
    vector<int> best = pop[0];
    cout << "Initial Energy: " << bestE << " kWh (Violations=" << bestV << ")\n";

    for (int g = 1; g <= gens; g++) {
        vector<double> fit(POP);
        for (int i = 0; i < POP; i++) {
            double e = 0; int v = 0; fit[i] = evalEV(pop[i], e, v);
            if (fit[i] > bestF) { bestF = fit[i]; best = pop[i]; bestE = e; bestV = v; }
        }
        if (g % 25 == 0 || g == gens) cout << "Gen " << g << " | Energy: " << bestE << " kWh | Violations: " << bestV << "\n";
        vector<vector<int>> np = {best};
        while ((int)np.size() < POP) {
            int p1 = rand()%POP, p2 = rand()%POP;
            if (fit[rand()%POP] > fit[p1]) p1 = rand()%POP;
            vector<int> ch(30);
            for (int c = 0; c < 30; c++) { ch[c] = (rand()%2 ? pop[p1][c] : pop[p2][c]); if (rand()%12 == 0) ch[c] = rand()%10; }
            np.push_back(ch);
        }
        pop = np;
    }
    for (int v = 0; v < 10; v++) {
        cout << "EV" << v+1 << ": ";
        for (int c = 0; c < 30; c++) if (best[c] == v) cout << "C" << c+1 << " ";
        cout << "\n";
    }
    cout << "Optimized Energy: " << bestE << " kWh | Violations: " << bestV << "\n";
    return 0;
}
