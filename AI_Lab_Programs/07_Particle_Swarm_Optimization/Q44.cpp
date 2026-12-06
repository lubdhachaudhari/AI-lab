// Q44: Feature Selection using Binary PSO (20 Features)
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double X[40][20]; int Y[40];
double rnd() { return (double)rand() / RAND_MAX; }

double evalFeat(const vector<int>& m, int& cnt) {
    cnt = 0; for (int f : m) cnt += f; if (!cnt) return 0;
    double m0[20]={0}, m1[20]={0}; int c0=0, c1=0;
    for (int i=0; i<24; i++) {
        if (Y[i]==0) { c0++; for (int f=0;f<20;f++) m0[f]+=X[i][f]; }
        else { c1++; for (int f=0;f<20;f++) m1[f]+=X[i][f]; }
    }
    for (int f=0;f<20;f++) { m0[f]/=c0; m1[f]/=c1; }
    int ok = 0;
    for (int i=24; i<40; i++) {
        double d0=0, d1=0;
        for (int f=0;f<20;f++) if (m[f]) { d0+=pow(X[i][f]-m0[f],2); d1+=pow(X[i][f]-m1[f],2); }
        if ((d0 <= d1 ? 0 : 1) == Y[i]) ok++;
    }
    return ok / 16.0;
}

int main() {
    srand(42);
    for (int i=0;i<40;i++) { Y[i]=i%2; for (int f=0;f<20;f++) {
        double n=rnd()*2-1; X[i][f]=(f<5)?((Y[i]?1.5:-1.5)+n*0.6):(n*3.5);
    }}
    int iters; cout << "Enter Binary PSO iterations (or 1 for 40): "; cin >> iters; if (iters <= 1) iters = 40;
    int dummy; double allAcc = evalFeat(vector<int>(20, 1), dummy);

    const int SW = 25;
    vector<vector<int>> x(SW, vector<int>(20)), pb(SW, vector<int>(20));
    vector<vector<double>> v(SW, vector<double>(20));
    vector<double> pbF(SW); vector<int> gb(20); double gbF=-1e9, gbAcc=0; int gbCnt=20;

    for (int i=0;i<SW;i++) {
        for (int f=0;f<20;f++) { x[i][f]=rand()%2; v[i][f]=rnd()*4-2; pb[i][f]=x[i][f]; }
        int c=0; double ac=evalFeat(x[i],c); pbF[i]=ac-0.015*c;
        if (pbF[i]>gbF) { gbF=pbF[i]; gb=x[i]; gbAcc=ac; gbCnt=c; }
    }
    for (int it=1; it<=iters; it++) {
        for (int i=0;i<SW;i++) {
            for (int f=0;f<20;f++) {
                v[i][f] = max(-4.0, min(4.0, 0.7*v[i][f] + 1.5*rnd()*(pb[i][f]-x[i][f]) + 1.5*rnd()*(gb[f]-x[i][f])));
                x[i][f] = (rnd() < 1.0/(1.0 + exp(-v[i][f]))) ? 1 : 0;
            }
            int c=0; double ac=evalFeat(x[i],c), f=ac-0.015*c;
            if (f > pbF[i]) { pbF[i]=f; pb[i]=x[i]; if (f>gbF) { gbF=f; gb=x[i]; gbAcc=ac; gbCnt=c; } }
        }
        if (it % 10 == 0 || it == iters) cout << "Iter " << it << " | Acc: " << gbAcc*100 << "% | Feats: " << gbCnt << "\n";
    }
    cout << "Selected: "; for (int f=0;f<20;f++) if (gb[f]) cout << "F" << f << " ";
    cout << "\nAll 20 Acc: " << allAcc*100 << "% | Selected (" << gbCnt << ") Acc: " << gbAcc*100 << "%\n";
    return 0;
}
