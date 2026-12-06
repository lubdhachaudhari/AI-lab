// Q25: Examination Timetable Optimization using Genetic Algorithm (10 Subjects, 15 Slots)
#include <iostream>
#include <vector>
#include <cstdlib>
using namespace std;

int conf[10][10] = {0};
int evalTT(const vector<int>& c, int& hits) {
    hits = 0;
    for (int i = 0; i < 10; i++)
        for (int j = i + 1; j < 10; j++)
            if (conf[i][j] && c[i] == c[j]) hits += conf[i][j];
    return 1000 - hits * 10;
}

int main() {
    srand(42);
    auto addC = [&](int a, int b, int w) { conf[a][b] = conf[b][a] = w; };
    addC(0,1,30); addC(0,4,45); addC(1,2,40); addC(2,3,35); addC(3,5,30);
    addC(4,9,35); addC(5,6,20); addC(6,7,30); addC(7,8,25); addC(8,9,20);

    int gens; cout << "Enter generations (or 1 for 80): "; cin >> gens; if (gens <= 1) gens = 80;
    const int POP = 50;
    vector<vector<int>> pop(POP, vector<int>(10));
    for (auto& p : pop) for (int& s : p) s = rand() % 15;

    int bestHits = 0, bestFit = evalTT(pop[0], bestHits);
    vector<int> best = pop[0];
    cout << "Initial Fitness: " << bestFit << " (Conflicts=" << bestHits << ")\n";

    for (int g = 1; g <= gens; g++) {
        vector<int> fit(POP);
        for (int i = 0; i < POP; i++) {
            int h = 0; fit[i] = evalTT(pop[i], h);
            if (fit[i] > bestFit) { bestFit = fit[i]; best = pop[i]; bestHits = h; }
        }
        if (g % 20 == 0 || g == gens) cout << "Gen " << g << " | Fitness: " << bestFit << " | Conflicts: " << bestHits << "\n";
        vector<vector<int>> np = {best};
        while ((int)np.size() < POP) {
            int p1 = rand()%POP, p2 = rand()%POP;
            if (fit[rand()%POP] > fit[p1]) p1 = rand()%POP;
            vector<int> ch(10); int cut = rand()%10;
            for (int i = 0; i < 10; i++) { ch[i] = (i < cut ? pop[p1][i] : pop[p2][i]); if (rand()%10 == 0) ch[i] = rand()%15; }
            np.push_back(ch);
        }
        pop = np;
    }
    for (int s = 0; s < 10; s++) cout << "Subj " << s+1 << " -> Day " << best[s]/3+1 << ", Slot " << best[s]%3+1 << "\n";
    cout << "Final Fitness: " << bestFit << " | Conflicts: " << bestHits << "\n";
    return 0;
}
