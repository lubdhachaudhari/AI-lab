/*
 * Problem 42: Solar Panel Tilt Angle Optimization using PSO
 * Description:
 *   Determines the optimal tilt angle (0 to 90 degrees) for solar panels
 *   under specified sunlight conditions (solar altitude/incidence angle)
 *   to maximize estimated electricity generation.
 *   Compares energy generation at initial and optimized tilt angles.
 */

#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <iomanip>

using namespace std;

const double PI = 3.14159265358979323846;

// Estimated daily solar energy (kWh) as a function of panel tilt and sun altitude
double estimateSolarEnergy(double tiltDeg, double sunAltitudeDeg, double irradiance) {
    // Optimal tilt occurs when panel normal aligns with sunlight (tilt = 90 - sunAltitude)
    double optimalTilt = 90.0 - sunAltitudeDeg;
    double diffRad = (tiltDeg - optimalTilt) * PI / 180.0;
    double cosFactor = cos(diffRad);
    if (cosFactor < 0) cosFactor = 0.0;
    // Slight reflection/soiling adjustment at extreme angles
    return irradiance * cosFactor * (1.0 - 0.0002 * fabs(tiltDeg - 30.0));
}

double rand01() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    cout << "====================================================\n";
    cout << " Q42: Solar Panel Tilt Angle Optimization (PSO)\n";
    cout << "====================================================\n";
    cout << "Enter sun elevation/altitude angle in degrees (10-85, or 1 for default 55 deg): ";

    double sunAlt;
    while (!(cin >> sunAlt) || sunAlt < 1.0 || sunAlt > 89.0) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid angle. Enter between 1 and 89: ";
    }
    if (fabs(sunAlt - 1.0) < 1e-6) sunAlt = 55.0;

    double irradiance = 6.5; // kWh/m^2/day peak potential
    double minTilt = 0.0, maxTilt = 90.0;

    const int SWARM = 15, MAX_ITER = 40;
    vector<double> pos(SWARM), vel(SWARM), pBest(SWARM), pBestVal(SWARM);
    double gBest = 0.0, gBestVal = -1.0;

    for (int i = 0; i < SWARM; i++) {
        pos[i] = minTilt + rand01() * (maxTilt - minTilt);
        vel[i] = (rand01() * 2.0 - 1.0) * 5.0;
        pBest[i] = pos[i];
        pBestVal[i] = estimateSolarEnergy(pos[i], sunAlt, irradiance);
        if (pBestVal[i] > gBestVal) { gBestVal = pBestVal[i]; gBest = pos[i]; }
    }

    double initAngle = 10.0; // Initial flat/unoptimized baseline
    double initEnergy = estimateSolarEnergy(initAngle, sunAlt, irradiance);

    cout << "\nInitial Reference Angle (" << initAngle << " deg) -> Energy: "
         << fixed << setprecision(3) << initEnergy << " kWh/m^2/day\n";
    cout << "Initial Swarm gBest Angle (" << gBest << " deg) -> Energy: " << gBestVal << " kWh/m^2/day\n\n";
    cout << "--- PSO Iterations ---\n";

    for (int it = 1; it <= MAX_ITER; it++) {
        for (int i = 0; i < SWARM; i++) {
            vel[i] = 0.7 * vel[i] + 1.5 * rand01() * (pBest[i] - pos[i])
                                  + 1.5 * rand01() * (gBest - pos[i]);
            pos[i] += vel[i];
            if (pos[i] < minTilt) { pos[i] = minTilt; vel[i] = 0; }
            if (pos[i] > maxTilt) { pos[i] = maxTilt; vel[i] = 0; }

            double val = estimateSolarEnergy(pos[i], sunAlt, irradiance);
            if (val > pBestVal[i]) {
                pBestVal[i] = val; pBest[i] = pos[i];
                if (val > gBestVal) { gBestVal = val; gBest = pos[i]; }
            }
        }
        if (it == 1 || it % 10 == 0 || it == MAX_ITER) {
            cout << "Iter " << setw(2) << it << " | gBest Tilt: " << fixed << setprecision(2)
                 << setw(6) << gBest << " deg | Estimated Energy: "
                 << setprecision(4) << gBestVal << " kWh/m^2/day\n";
        }
    }

    cout << "\n=== Optimal Solar Panel Tilt Angle ===\n";
    cout << "Sun Altitude Angle        : " << fixed << setprecision(2) << sunAlt << " deg\n";
    cout << "Initial Baseline (" << initAngle << " deg): " << setprecision(4) << initEnergy << " kWh/m^2/day\n";
    cout << "Optimized Tilt (" << setprecision(2) << gBest << " deg)  : "
         << setprecision(4) << gBestVal << " kWh/m^2/day\n";

    return 0;
}
