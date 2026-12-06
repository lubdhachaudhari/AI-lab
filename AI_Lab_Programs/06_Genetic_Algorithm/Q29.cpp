// Q29: Traffic Signal Optimization using Genetic Algorithm
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double vol[4] = {0.42, 0.25, 0.36, 0.18};
double waitTime(const vector<double>& g) {
    double tw = 0, tf = 0, sumG = 0;
    for (int i=0; i<4; i++) {
        double red = 120.0 - g[i], ov = max(0.0, vol[i] - (g[i]/120.0)*1.1);
        tw += ((red*red)/240.0 + ov*120.0) * vol[i]; tf += vol[i]; sumG += g[i];
    }
    return tw/tf + fabs(sumG - 140.0)*0.15;
}

int main() {
    srand(42);
    int gens; cout << "Enter generations (or 1 for 80): "; cin >> gens; if (gens <= 1) gens = 80;
    const int POP = 40;
    vector<vector<double>> pop(POP, vector<double>(4));
    for (auto& p : pop) for (double& x : p) x = 15 + ((double)rand()/RAND_MAX)*45;

    vector<double> best = {30,30,30,30}; double initW = waitTime(best), bestW = initW;
    cout << "Initial Avg Wait (30s each): " << initW << " sec\n";

    for (int g=1; g<=gens; g++) {
        vector<double> w(POP);
        for (int i=0; i<POP; i++) { w[i]=waitTime(pop[i]); if (w[i]<bestW) { bestW=w[i]; best=pop[i]; } }
        if (g % 20 == 0 || g == gens) cout << "Gen " << g << " | Avg Wait: " << bestW << " sec\n";
        vector<vector<double>> np = {best};
        while ((int)np.size() < POP) {
            int p1 = rand()%POP, p2 = rand()%POP;
            if (w[rand()%POP] < w[p1]) p1 = rand()%POP;
            vector<double> ch(4); double a = (double)rand()/RAND_MAX;
            for (int s=0; s<4; s++) {
                ch[s] = a*pop[p1][s] + (1-a)*pop[p2][s] + (rand()%4==0 ? ((double)rand()/RAND_MAX*8-4) : 0);
                ch[s] = max(15.0, min(60.0, ch[s]));
            }
            np.push_back(ch);
        }
        pop = np;
    }
    cout << "Optimized Green Times: "; for (double x : best) cout << x << "s ";
    cout << "\nReduced Wait: " << initW << "s -> " << bestW << "s\n";
    return 0;
}
