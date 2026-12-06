// Q30: Economic Load Dispatch using Genetic Algorithm (5 Generators)
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double pMin[5]={50,40,60,30,50}, pMax[5]={200,180,250,150,220};
double ca[5]={0.008,0.01,0.006,0.012,0.007}, cb[5]={7,6.5,7.5,6,7.2}, cc[5]={100,120,150,90,110};

double evalELD(const vector<double>& P, double dem, double& cost, double& tot) {
    cost = tot = 0;
    for (int i=0; i<5; i++) { tot += P[i]; cost += ca[i]*P[i]*P[i] + cb[i]*P[i] + cc[i]; }
    return cost + fabs(tot - dem) * 200.0;
}

int main() {
    srand(42);
    double dem; cout << "Enter demand MW (400-900, or 1 for 650): ";
    if (!(cin >> dem) || dem <= 0) { cout << "Invalid.\n"; return 1; }
    if (dem == 1) dem = 650;

    const int POP = 60;
    vector<vector<double>> pop(POP, vector<double>(5));
    for (auto& p : pop) for (int g=0; g<5; g++) p[g] = pMin[g] + ((double)rand()/RAND_MAX)*(pMax[g]-pMin[g]);

    double bestC=0, bestP=0, bestF=evalELD(pop[0], dem, bestC, bestP); vector<double> best=pop[0];
    cout << "Initial Cost: $" << bestC << " (Power=" << bestP << " MW)\n";

    for (int gen=1; gen<=120; gen++) {
        vector<double> f(POP);
        for (int i=0; i<POP; i++) {
            double c=0, p=0; f[i]=evalELD(pop[i], dem, c, p);
            if (f[i] < bestF) { bestF=f[i]; best=pop[i]; bestC=c; bestP=p; }
        }
        if (gen % 30 == 0) cout << "Gen " << gen << " | Power: " << bestP << " MW | Cost: $" << bestC << "\n";
        vector<vector<double>> np = {best};
        while ((int)np.size() < POP) {
            int p1=rand()%POP, p2=rand()%POP;
            if (f[rand()%POP] < f[p1]) p1 = rand()%POP;
            vector<double> ch(5); double a=(double)rand()/RAND_MAX;
            for (int g=0; g<5; g++) {
                ch[g] = a*pop[p1][g] + (1-a)*pop[p2][g] + (rand()%4==0 ? ((double)rand()/RAND_MAX*24-12) : 0);
                ch[g] = max(pMin[g], min(pMax[g], ch[g]));
            }
            np.push_back(ch);
        }
        pop = np;
    }
    cout << "Schedule (MW): "; for (double x : best) cout << x << " ";
    cout << "\nTotal Power: " << bestP << " MW | Total Cost: $" << bestC << "\n";
    return 0;
}
