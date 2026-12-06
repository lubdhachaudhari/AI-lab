// Q34: Wireless Sensor Network Placement using Genetic Algorithm
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

struct Sensor { double x, y; int on; };

double evalWSN(const vector<Sensor>& s, double& covPct, int& act) {
    act = 0; for (auto& k : s) act += k.on;
    int cov = 0, ov = 0;
    for (int gx=0; gx<20; gx++) for (int gy=0; gy<20; gy++) {
        int hits = 0;
        for (auto& k : s) if (k.on && hypot(gx+0.5-k.x, gy+0.5-k.y) <= 5.5) hits++;
        if (hits >= 1) cov++;
        if (hits > 1) ov += hits - 1;
    }
    covPct = cov * 100.0 / 400.0;
    return covPct - act * 2.0 - ov * 0.08;
}

int main() {
    srand(42);
    int gens; cout << "Enter generations (or 1 for 60): "; cin >> gens; if (gens <= 1) gens = 60;
    const int POP = 40;
    vector<vector<Sensor>> pop(POP, vector<Sensor>(8));
    for (auto& p : pop) for (auto& s : p) s = {((double)rand()/RAND_MAX)*20, ((double)rand()/RAND_MAX)*20, 1};

    double bestCov=0; int bestAct=8;
    double bestF = evalWSN(pop[0], bestCov, bestAct); vector<Sensor> best = pop[0];
    cout << "Initial Coverage: " << bestCov << "% (" << bestAct << " sensors)\n";

    for (int g=1; g<=gens; g++) {
        vector<double> f(POP);
        for (int i=0;i<POP;i++) {
            double c=0; int a=0; f[i]=evalWSN(pop[i], c, a);
            if (f[i]>bestF) { bestF=f[i]; best=pop[i]; bestCov=c; bestAct=a; }
        }
        if (g % 15 == 0 || g == gens) cout << "Gen " << g << " | Cov: " << bestCov << "% | Active: " << bestAct << "\n";
        vector<vector<Sensor>> np = {best};
        while ((int)np.size() < POP) {
            int p1=rand()%POP, p2=rand()%POP;
            if (f[rand()%POP] > f[p1]) p1 = rand()%POP;
            vector<Sensor> ch(8);
            for (int k=0;k<8;k++) {
                ch[k] = (rand()%2 ? pop[p1][k] : pop[p2][k]);
                if (rand()%5==0) { ch[k].x=max(0.0,min(20.0,ch[k].x+((double)rand()/RAND_MAX*4-2))); ch[k].y=max(0.0,min(20.0,ch[k].y+((double)rand()/RAND_MAX*4-2))); }
                if (rand()%12==0) ch[k].on = 1 - ch[k].on;
            }
            np.push_back(ch);
        }
        pop = np;
    }
    cout << "Optimized Coverage: " << bestCov << "% using " << bestAct << " sensors\n";
    return 0;
}
