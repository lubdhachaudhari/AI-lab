// Q35: Traffic Signal Optimization using PSO
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double vol[4] = {0.42, 0.25, 0.36, 0.18};
double rnd() { return (double)rand() / RAND_MAX; }

double waitTime(const vector<double>& g) {
    double tw = 0, tf = 0, sG = 0;
    for (int i=0; i<4; i++) {
        double red = 120.0 - g[i], ov = max(0.0, vol[i] - (g[i]/120.0)*1.1);
        tw += ((red*red)/240.0 + ov*120.0)*vol[i]; tf += vol[i]; sG += g[i];
    }
    return tw/tf + fabs(sG - 140.0)*0.15;
}

int main() {
    srand(42);
    int iters; cout << "Enter PSO iterations (or 1 for 60): "; cin >> iters; if (iters <= 1) iters = 60;
    const int SW = 25;
    vector<vector<double>> x(SW, vector<double>(4)), v(SW, vector<double>(4)), pb(SW, vector<double>(4));
    vector<double> pbV(SW), gb(4); double gbV = 1e9;

    for (int i=0; i<SW; i++) {
        for (int d=0; d<4; d++) { x[i][d]=15+rnd()*45; v[i][d]=rnd()*4-2; pb[i][d]=x[i][d]; }
        pbV[i] = waitTime(x[i]);
        if (pbV[i] < gbV) { gbV = pbV[i]; gb = x[i]; }
    }
    cout << "Initial gBest Wait: " << gbV << " sec\n";

    for (int it=1; it<=iters; it++) {
        for (int i=0; i<SW; i++) {
            for (int d=0; d<4; d++) {
                v[i][d] = 0.72*v[i][d] + 1.49*rnd()*(pb[i][d]-x[i][d]) + 1.49*rnd()*(gb[d]-x[i][d]);
                x[i][d] = max(15.0, min(60.0, x[i][d] + v[i][d]));
            }
            double val = waitTime(x[i]);
            if (val < pbV[i]) { pbV[i]=val; pb[i]=x[i]; if (val<gbV) { gbV=val; gb=x[i]; } }
        }
        if (it % 15 == 0 || it == iters) cout << "Iter " << it << " | gBest Wait: " << gbV << " sec\n";
    }
    cout << "pBest[0] Wait: " << pbV[0] << "s | Optimized Green Times: ";
    for (double g : gb) cout << g << "s "; cout << "\nMinimum Avg Wait: " << gbV << " sec\n";
    return 0;
}
