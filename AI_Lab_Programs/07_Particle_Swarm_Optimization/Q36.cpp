// Q36: Electric Vehicle Fleet Energy Optimization using PSO (10 EVs, 30 Customers)
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double cx[30], cy[30], dem[30];
double rnd() { return (double)rand() / RAND_MAX; }

double evalEV(const vector<double>& p, double& rawE, int& viol) {
    vector<int> r[10];
    for (int c=0; c<30; c++) r[min(9, max(0, (int)floor(p[c])))].push_back(c);
    rawE = 0; viol = 0; double pen = 0;
    for (int v=0; v<10; v++) {
        double ld=0, en=0, px=50, py=50;
        for (int c : r[v]) { ld+=dem[c]; en+=hypot(cx[c]-px, cy[c]-py)*0.6; px=cx[c]; py=cy[c]; }
        if (!r[v].empty()) en += hypot(50-px, 50-py)*0.6;
        rawE += en;
        if (ld > 80) { viol++; pen += (ld-80)*40; }
        if (en > 180){ viol++; pen += (en-180)*40; }
    }
    return rawE + pen;
}

int main() {
    srand(42);
    for (int i=0; i<30; i++) { cx[i]=15+(i*17)%75; cy[i]=15+(i*23)%75; dem[i]=10+(i%4)*5; }
    int iters; cout << "Enter PSO iterations (or 1 for 80): "; cin >> iters; if (iters <= 1) iters = 80;

    const int SW = 30;
    vector<vector<double>> x(SW, vector<double>(30)), v(SW, vector<double>(30)), pb(SW, vector<double>(30));
    vector<double> pbF(SW), gb(30); double gbF=1e9, gbE=0; int gbV=0;

    for (int i=0; i<SW; i++) {
        for (int d=0; d<30; d++) { x[i][d]=rnd()*9.99; v[i][d]=rnd()*2-1; pb[i][d]=x[i][d]; }
        double e=0; int vl=0; pbF[i]=evalEV(x[i], e, vl);
        if (pbF[i]<gbF) { gbF=pbF[i]; gb=x[i]; gbE=e; gbV=vl; }
    }
    double initE = gbE;
    cout << "Before PSO -> Energy: " << initE << " kWh (Viol=" << gbV << ")\n";

    for (int it=1; it<=iters; it++) {
        for (int i=0; i<SW; i++) {
            for (int d=0; d<30; d++) {
                v[i][d] = 0.7*v[i][d] + 1.5*rnd()*(pb[i][d]-x[i][d]) + 1.5*rnd()*(gb[d]-x[i][d]);
                x[i][d] = max(0.0, min(9.99, x[i][d] + v[i][d]));
            }
            double e=0; int vl=0; double f = evalEV(x[i], e, vl);
            if (f < pbF[i]) { pbF[i]=f; pb[i]=x[i]; if (f<gbF) { gbF=f; gb=x[i]; gbE=e; gbV=vl; } }
        }
        if (it % 20 == 0 || it == iters) cout << "Iter " << it << " | gBest Energy: " << gbE << " kWh | Viol: " << gbV << "\n";
    }
    cout << "Energy Before: " << initE << " kWh | After: " << gbE << " kWh (Violations=" << gbV << ")\n";
    return 0;
}
