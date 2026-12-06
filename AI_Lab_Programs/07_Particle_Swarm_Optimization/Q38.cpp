// Q38: Wireless Sensor Network Placement using PSO
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double rnd() { return (double)rand() / RAND_MAX; }

double coverage(const vector<double>& p, int nS) {
    int cov = 0;
    for (int gx=0; gx<20; gx++) for (int gy=0; gy<20; gy++)
        for (int s=0; s<nS; s++)
            if (hypot(gx+0.5-p[2*s], gy+0.5-p[2*s+1]) <= 5.5) { cov++; break; }
    return cov * 100.0 / 400.0;
}

int main() {
    srand(42);
    int nS; cout << "Enter number of sensors (or 1 for 6): "; cin >> nS; if (nS <= 1) nS = 6;
    int DIM = 2 * nS; const int SW = 25;
    vector<vector<double>> x(SW, vector<double>(DIM)), v(SW, vector<double>(DIM)), pb(SW, vector<double>(DIM));
    vector<double> pbC(SW), gb(DIM); double gbC = -1;

    for (int i=0; i<SW; i++) {
        for (int d=0; d<DIM; d++) { x[i][d]=rnd()*20; v[i][d]=rnd()*4-2; pb[i][d]=x[i][d]; }
        pbC[i] = coverage(x[i], nS);
        if (pbC[i] > gbC) { gbC=pbC[i]; gb=x[i]; }
    }
    cout << "Initial Coverage: " << gbC << "%\n";

    for (int it=1; it<=50; it++) {
        for (int i=0; i<SW; i++) {
            for (int d=0; d<DIM; d++) {
                v[i][d] = 0.72*v[i][d] + 1.49*rnd()*(pb[i][d]-x[i][d]) + 1.49*rnd()*(gb[d]-x[i][d]);
                x[i][d] = max(0.0, min(20.0, x[i][d] + v[i][d]));
            }
            double c = coverage(x[i], nS);
            if (c > pbC[i]) { pbC[i]=c; pb[i]=x[i]; if (c>gbC) { gbC=c; gb=x[i]; } }
        }
        if (it % 10 == 0) cout << "Iter " << it << " | Coverage: " << gbC << "%\n";
    }
    for (int s=0; s<nS; s++) cout << "Sensor " << s+1 << ": (" << gb[2*s] << ", " << gb[2*s+1] << ")\n";
    cout << "Max Coverage: " << gbC << "%\n";
    return 0;
}
