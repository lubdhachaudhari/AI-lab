// Q32: Feature Selection using Binary Genetic Algorithm (20 Features)
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double X[40][20]; int Y[40];

double evalMask(const vector<int>& m, int& cnt) {
    cnt = 0; for (int f : m) cnt += f; if (!cnt) return 0;
    double m0[20]={0}, m1[20]={0}; int c0=0, c1=0;
    for (int i=0; i<24; i++) {
        if (Y[i]==0) { c0++; for (int f=0;f<20;f++) m0[f]+=X[i][f]; }
        else { c1++; for (int f=0;f<20;f++) m1[f]+=X[i][f]; }
    }
    for (int f=0;f<20;f++) { m0[f]/=c0; m1[f]/=c1; }
    int ok = 0;
    for (int i=24; i<40; i++) {
        double d0=0, d1=0;
        for (int f=0;f<20;f++) if (m[f]) { d0+=pow(X[i][f]-m0[f],2); d1+=pow(X[i][f]-m1[f],2); }
        if ((d0 <= d1 ? 0 : 1) == Y[i]) ok++;
    }
    return ok / 16.0;
}

int main() {
    srand(42);
    for (int i=0;i<40;i++) { Y[i]=i%2; for (int f=0;f<20;f++) {
        double n = ((double)rand()/RAND_MAX)*2-1;
        X[i][f] = (f<5) ? ((Y[i]?1.5:-1.5)+n*0.6) : (n*3.5);
    }}
    int gens; cout << "Enter generations (or 1 for 50): "; cin >> gens; if (gens <= 1) gens = 50;
    int dummy; double allAcc = evalMask(vector<int>(20, 1), dummy);

    const int POP = 40;
    vector<vector<int>> pop(POP, vector<int>(20));
    for (auto& p : pop) for (int& b : p) b = rand()%2;
    vector<int> best(20, 1); double bestF = -1, bestAcc = 0; int bestCnt = 20;

    for (int g=1; g<=gens; g++) {
        vector<double> fit(POP);
        for (int i=0;i<POP;i++) {
            int c=0; double acc=evalMask(pop[i], c); fit[i]=acc-0.015*c;
            if (fit[i]>bestF) { bestF=fit[i]; best=pop[i]; bestAcc=acc; bestCnt=c; }
        }
        if (g % 10 == 0 || g == gens) cout << "Gen " << g << " | Acc: " << bestAcc*100 << "% | Feats: " << bestCnt << "\n";
        vector<vector<int>> np = {best};
        while ((int)np.size() < POP) {
            int p1=rand()%POP, p2=rand()%POP;
            if (fit[rand()%POP] > fit[p1]) p1 = rand()%POP;
            vector<int> ch(20); int cut = rand()%20;
            for (int f=0;f<20;f++) { ch[f]=(f<cut?pop[p1][f]:pop[p2][f]); if (rand()%12==0) ch[f]=1-ch[f]; }
            np.push_back(ch);
        }
        pop = np;
    }
    cout << "Selected: "; for (int f=0;f<20;f++) if (best[f]) cout << "F" << f << " ";
    cout << "\nAll 20 Acc: " << allAcc*100 << "% | Selected (" << bestCnt << ") Acc: " << bestAcc*100 << "%\n";
    return 0;
}
