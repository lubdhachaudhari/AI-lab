// Q39: Economic Load Dispatch using PSO (5 Generators)
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double pMin[5]={50,40,60,30,50}, pMax[5]={200,180,250,150,220};
double ca[5]={0.008,0.01,0.006,0.012,0.007}, cb[5]={7,6.5,7.5,6,7.2}, cc[5]={100,120,150,90,110};
double rnd() { return (double)rand() / RAND_MAX; }

double evalELD(const vector<double>& P, double dem, double& cost, double& tot) {
    cost = tot = 0;
    for (int i=0; i<5; i++) { tot += P[i]; cost += ca[i]*P[i]*P[i] + cb[i]*P[i] + cc[i]; }
    return cost + fabs(tot - dem) * 250.0;
}

int main() {
    srand(42);
    double dem; cout << "Enter demand MW (400-900, or 1 for 650): ";
    if (!(cin >> dem) || dem <= 0) { cout << "Invalid.\n"; return 1; }
    if (dem == 1) dem = 650;

    const int SW = 35;
    vector<vector<double>> x(SW, vector<double>(5)), v(SW, vector<double>(5)), pb(SW, vector<double>(5));
    vector<double> pbF(SW), gb(5); double gbF=1e9, gbC=0, gbP=0;

    for (int i=0; i<SW; i++) {
        for (int g=0; g<5; g++) { x[i][g]=pMin[g]+rnd()*(pMax[g]-pMin[g]); v[i][g]=rnd()*20-10; pb[i][g]=x[i][g]; }
        double c=0, p=0; pbF[i]=evalELD(x[i], dem, c, p);
        if (pbF[i]<gbF) { gbF=pbF[i]; gb=x[i]; gbC=c; gbP=p; }
    }
    cout << "Initial Cost: $" << gbC << " (" << gbP << " MW)\n";

    for (int it=1; it<=120; it++) {
        for (int i=0; i<SW; i++) {
            for (int g=0; g<5; g++) {
                v[i][g] = 0.7*v[i][g] + 1.5*rnd()*(pb[i][g]-x[i][g]) + 1.5*rnd()*(gb[g]-x[i][g]);
                x[i][g] = max(pMin[g], min(pMax[g], x[i][g] + v[i][g]));
            }
            double c=0, p=0; double f = evalELD(x[i], dem, c, p);
            if (f < pbF[i]) { pbF[i]=f; pb[i]=x[i]; if (f<gbF) { gbF=f; gb=x[i]; gbC=c; gbP=p; } }
        }
        if (it % 30 == 0) cout << "Iter " << it << " | Power: " << gbP << " MW | Cost: $" << gbC << "\n";
    }
    cout << "Power Outputs: "; for (double p : gb) cout << p << " ";
    cout << "\nTotal Power: " << gbP << " MW | Generation Cost: $" << gbC << "\n";
    return 0;
}
