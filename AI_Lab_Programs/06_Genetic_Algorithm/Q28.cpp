// Q28: Cloud VM Task Allocation using Genetic Algorithm (10 VMs, 20 Tasks)
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double tCpu[20], tMem[20];

double evalVM(const vector<int>& a, double& imb, int& ov) {
    double uc[10]={0}, um[10]={0}, sumU=0, u[10];
    for (int t=0; t<20; t++) { uc[a[t]] += tCpu[t]; um[a[t]] += tMem[t]; }
    ov = 0; double pen = 0;
    for (int v=0; v<10; v++) {
        if (uc[v] > 100) { ov++; pen += (uc[v]-100)*50; }
        if (um[v] > 128) { ov++; pen += (um[v]-128)*50; }
        u[v] = 0.5*(uc[v]/100.0 + um[v]/128.0); sumU += u[v];
    }
    double mean = sumU/10.0, var = 0;
    for (int v=0; v<10; v++) var += pow(u[v]-mean, 2);
    imb = sqrt(var/10.0);
    return 1000.0 / (1.0 + imb*100.0 + pen);
}

int main() {
    srand(42);
    for (int t=0; t<20; t++) { tCpu[t]=15+(t*7)%25; tMem[t]=16+(t*11)%32; }
    int gens; cout << "Enter generations (or 1 for 80): "; cin >> gens; if (gens <= 1) gens = 80;
    const int POP = 50;
    vector<vector<int>> pop(POP, vector<int>(20));
    for (auto& p : pop) for (int& v : p) v = rand()%10;
    double bestImb=0, bestF=0; int bestOv=0;
    bestF = evalVM(pop[0], bestImb, bestOv); vector<int> best = pop[0];
    cout << "Before Opt -> Imbalance: " << bestImb << " | Overloads: " << bestOv << "\n";

    for (int g=1; g<=gens; g++) {
        vector<double> fit(POP);
        for (int i=0;i<POP;i++) {
            double imb=0; int ov=0; fit[i]=evalVM(pop[i], imb, ov);
            if (fit[i]>bestF) { bestF=fit[i]; best=pop[i]; bestImb=imb; bestOv=ov; }
        }
        if (g % 20 == 0 || g == gens) cout << "Gen " << g << " | Imbalance: " << bestImb << " | Overloads: " << bestOv << "\n";
        vector<vector<int>> np = {best};
        while ((int)np.size() < POP) {
            int p1=rand()%POP, p2=rand()%POP;
            if (fit[rand()%POP] > fit[p1]) p1 = rand()%POP;
            vector<int> ch(20);
            for (int t=0; t<20; t++) { ch[t]=(rand()%2?pop[p1][t]:pop[p2][t]); if (rand()%10==0) ch[t]=rand()%10; }
            np.push_back(ch);
        }
        pop = np;
    }
    cout << "After Opt -> Imbalance: " << bestImb << " | Overloads: " << bestOv << " | Fitness: " << bestF << "\n";
    return 0;
}
