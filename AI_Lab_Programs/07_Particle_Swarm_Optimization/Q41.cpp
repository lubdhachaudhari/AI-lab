// Q41: Municipal Water Distribution Optimization using PSO
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double dem[5]={40,55,35,65,50}, cap[5]={80,90,75,100,85}, pCost[5]={1.2,1.5,1.1,1.8,1.4};
double rnd() { return (double)rand() / RAND_MAX; }

double evalWater(const vector<double>& f, double& en, int& viol) {
    en = 0; viol = 0; double pen = 0;
    for (int i=0; i<5; i++) {
        en += pCost[i]*f[i] + 0.02*f[i]*f[i];
        if (f[i] < dem[i]) { viol++; pen += (dem[i]-f[i])*100; }
        if (f[i] > cap[i]) { viol++; pen += (f[i]-cap[i])*100; }
    }
    return en + pen;
}

int main() {
    srand(42);
    int iters; cout << "Enter PSO iterations (or 1 for 80): "; cin >> iters; if (iters <= 1) iters = 80;
    const int SW = 25;
    vector<vector<double>> x(SW, vector<double>(5)), v(SW, vector<double>(5)), pb(SW, vector<double>(5));
    vector<double> pbF(SW), gb(5); double gbF=1e9, gbE=0; int gbV=0;

    for (int i=0; i<SW; i++) {
        for (int d=0; d<5; d++) { x[i][d]=rnd()*cap[d]; v[i][d]=rnd()*10-5; pb[i][d]=x[i][d]; }
        double e=0; int vl=0; pbF[i]=evalWater(x[i], e, vl);
        if (pbF[i]<gbF) { gbF=pbF[i]; gb=x[i]; gbE=e; gbV=vl; }
    }
    for (int it=1; it<=iters; it++) {
        for (int i=0; i<SW; i++) {
            for (int d=0; d<5; d++) {
                v[i][d] = 0.7*v[i][d] + 1.5*rnd()*(pb[i][d]-x[i][d]) + 1.5*rnd()*(gb[d]-x[i][d]);
                x[i][d] = max(0.0, min(cap[d], x[i][d] + v[i][d]));
            }
            double e=0; int vl=0; double f = evalWater(x[i], e, vl);
            if (f < pbF[i]) { pbF[i]=f; pb[i]=x[i]; if (f<gbF) { gbF=f; gb=x[i]; gbE=e; gbV=vl; } }
        }
        if (it % 20 == 0 || it == iters) cout << "Iter " << it << " | Pumping Energy: " << gbE << " kWh\n";
    }
    for (int d=0; d<5; d++) cout << "Area " << d+1 << ": " << gb[d] << " kL/hr (dem=" << dem[d] << ")\n";
    cout << "Total Pumping Energy: " << gbE << " kWh (Violations=" << gbV << ")\n";
    return 0;
}
