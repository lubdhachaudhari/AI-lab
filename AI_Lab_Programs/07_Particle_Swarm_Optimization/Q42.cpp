// Q42: Solar Panel Tilt Angle Optimization using PSO
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double rnd() { return (double)rand() / RAND_MAX; }
double solarEnergy(double tilt, double sunAlt) {
    double opt = 90.0 - sunAlt;
    double cf = max(0.0, cos((tilt - opt) * 3.14159265 / 180.0));
    return 6.5 * cf * (1.0 - 0.0002 * fabs(tilt - 30.0));
}

int main() {
    srand(42);
    double sunAlt; cout << "Enter sun elevation angle (10-85, or 1 for 55): ";
    if (!(cin >> sunAlt) || sunAlt < 1 || sunAlt > 89) { cout << "Invalid.\n"; return 1; }
    if (sunAlt == 1) sunAlt = 55;

    const int SW = 15;
    vector<double> x(SW), v(SW), pb(SW), pbV(SW);
    double gb = 0, gbV = -1, initE = solarEnergy(10.0, sunAlt);
    for (int i=0; i<SW; i++) {
        x[i]=rnd()*90; v[i]=rnd()*6-3; pb[i]=x[i]; pbV[i]=solarEnergy(x[i], sunAlt);
        if (pbV[i] > gbV) { gbV=pbV[i]; gb=x[i]; }
    }
    cout << "Initial Angle (10 deg): " << initE << " kWh/m^2/day\n";
    for (int it=1; it<=40; it++) {
        for (int i=0; i<SW; i++) {
            v[i] = 0.7*v[i] + 1.5*rnd()*(pb[i]-x[i]) + 1.5*rnd()*(gb-x[i]);
            x[i] = max(0.0, min(90.0, x[i] + v[i]));
            double val = solarEnergy(x[i], sunAlt);
            if (val > pbV[i]) { pbV[i]=val; pb[i]=x[i]; if (val>gbV) { gbV=val; gb=x[i]; } }
        }
        if (it % 10 == 0) cout << "Iter " << it << " | Tilt: " << gb << " deg | Energy: " << gbV << "\n";
    }
    cout << "Optimized Tilt: " << gb << " deg | Energy: " << gbV << " kWh/m^2/day\n";
    return 0;
}
