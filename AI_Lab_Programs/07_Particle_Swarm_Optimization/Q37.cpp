// Q37: Cloud VM Resource Allocation using PSO (10 VMs, 20 Tasks)
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double tCpu[20], tMem[20];
double rnd() { return (double)rand() / RAND_MAX; }

double evalVM(const vector<double>& p, double& imb, int& ov) {
    double uc[10]={0}, um[10]={0}, sumU=0, u[10];
    for (int t=0; t<20; t++) { int vm=min(9,max(0,(int)floor(p[t]))); uc[vm]+=tCpu[t]; um[vm]+=tMem[t]; }
    ov = 0; double pen = 0;
    for (int v=0; v<10; v++) {
        if (uc[v]>100) { ov++; pen+=(uc[v]-100)*20; }
        if (um[v]>128) { ov++; pen+=(um[v]-128)*20; }
        u[v] = 0.5*(uc[v]/100.0 + um[v]/128.0); sumU += u[v];
    }
    double mean = sumU/10.0, var = 0;
    for (int v=0; v<10; v++) var += pow(u[v]-mean, 2);
    imb = sqrt(var/10.0);
    return imb*100.0 + pen;
}

int main() {
    srand(42);
    for (int t=0; t<20; t++) { tCpu[t]=15+(t*7)%25; tMem[t]=16+(t*11)%32; }
    int iters; cout << "Enter PSO iterations (or 1 for 80): "; cin >> iters; if (iters <= 1) iters = 80;
    const int SW = 30;
    vector<vector<double>> x(SW, vector<double>(20)), v(SW, vector<double>(20)), pb(SW, vector<double>(20));
    vector<double> pbF(SW), gb(20); double gbF=1e9, gbImb=0; int gbOv=0;

    for (int i=0; i<SW; i++) {
        for (int t=0; t<20; t++) { x[i][t]=rnd()*9.99; v[i][t]=rnd()*2-1; pb[i][t]=x[i][t]; }
        double imb=0; int ov=0; pbF[i]=evalVM(x[i], imb, ov);
        if (pbF[i]<gbF) { gbF=pbF[i]; gb=x[i]; gbImb=imb; gbOv=ov; }
    }
    double initImb = gbImb;
    cout << "Before PSO -> Imbalance: " << initImb << " (Overloads=" << gbOv << ")\n";

    for (int it=1; it<=iters; it++) {
        for (int i=0; i<SW; i++) {
            for (int t=0; t<20; t++) {
                v[i][t] = 0.7*v[i][t] + 1.5*rnd()*(pb[i][t]-x[i][t]) + 1.5*rnd()*(gb[t]-x[i][t]);
                x[i][t] = max(0.0, min(9.99, x[i][t] + v[i][t]));
            }
            double imb=0; int ov=0; double f = evalVM(x[i], imb, ov);
            if (f < pbF[i]) { pbF[i]=f; pb[i]=x[i]; if (f<gbF) { gbF=f; gb=x[i]; gbImb=imb; gbOv=ov; } }
        }
        if (it % 20 == 0 || it == iters) cout << "Iter " << it << " | gBest Imbalance: " << gbImb << " | Overloads: " << gbOv << "\n";
    }
    cout << "Imbalance Before: " << initImb << " | After: " << gbImb << " (Overloads=" << gbOv << ")\n";
    return 0;
}
