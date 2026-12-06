// Q40: Manufacturing Production Allocation using PSO
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

int pTime[8][3]={{4,6,5},{5,4,7},{6,5,4},{3,5,6},{7,4,5},{4,6,4},{5,5,6},{6,4,5}};
int pCost[8][3]={{40,55,50},{52,42,60},{58,48,38},{35,45,52},{65,44,48},{42,58,40},{48,46,54},{56,39,49}};
double rnd() { return (double)rand() / RAND_MAX; }

double evalProd(const vector<double>& p, double& cost, double& mk, int& viol) {
    double mT[3]={0}; cost=0; mk=0; viol=0; double pen=0;
    for (int i=0; i<8; i++) { int m=min(2,max(0,(int)floor(p[i]))); mT[m]+=pTime[i][m]; cost+=pCost[i][m]; }
    for (int m=0; m<3; m++) { mk=max(mk,mT[m]); if (mT[m]>16) { viol++; pen+=(mT[m]-16)*100; } }
    return cost + mk*10 + pen;
}

int main() {
    srand(42);
    int iters; cout << "Enter PSO iterations (or 1 for 60): "; cin >> iters; if (iters <= 1) iters = 60;
    const int SW = 25;
    vector<vector<double>> x(SW, vector<double>(8)), v(SW, vector<double>(8)), pb(SW, vector<double>(8));
    vector<double> pbF(SW), gb(8); double gbF=1e9, gbC=0, gbMk=0; int gbV=0;

    for (int i=0; i<SW; i++) {
        for (int p=0; p<8; p++) { x[i][p]=rnd()*2.99; v[i][p]=rnd()*2-1; pb[i][p]=x[i][p]; }
        double c=0, mk=0; int vl=0; pbF[i]=evalProd(x[i], c, mk, vl);
        if (pbF[i]<gbF) { gbF=pbF[i]; gb=x[i]; gbC=c; gbMk=mk; gbV=vl; }
    }
    for (int it=1; it<=iters; it++) {
        for (int i=0; i<SW; i++) {
            for (int p=0; p<8; p++) {
                v[i][p] = 0.7*v[i][p] + 1.5*rnd()*(pb[i][p]-x[i][p]) + 1.5*rnd()*(gb[p]-x[i][p]);
                x[i][p] = max(0.0, min(2.99, x[i][p] + v[i][p]));
            }
            double c=0, mk=0; int vl=0; double f = evalProd(x[i], c, mk, vl);
            if (f < pbF[i]) { pbF[i]=f; pb[i]=x[i]; if (f<gbF) { gbF=f; gb=x[i]; gbC=c; gbMk=mk; gbV=vl; } }
        }
        if (it % 15 == 0 || it == iters) cout << "Iter " << it << " | Cost: $" << gbC << " | Time: " << gbMk << "h\n";
    }
    for (int p=0; p<8; p++) cout << "Product P" << p+1 << " -> Machine M" << min(2,max(0,(int)floor(gb[p])))+1 << "\n";
    cout << "Total Cost: $" << gbC << " | Completion Time: " << gbMk << " hrs (Viol=" << gbV << ")\n";
    return 0;
}
