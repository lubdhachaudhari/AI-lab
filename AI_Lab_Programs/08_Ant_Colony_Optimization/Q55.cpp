// Q55: Feature Selection using ACO (20 Features)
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
    int iters; cout << "Enter ACO iterations (or 1 for 30): "; cin >> iters; if (iters <= 1) iters = 30;
    int dummy; double allAcc = evalFeat(vector<int>(20, 1), dummy);

    vector<double> tau(20, 1.0), eta(20, 0.1);
    for (int f=0;f<20;f++) {
        double s0=0, s1=0; for (int i=0;i<24;i++) (Y[i]?s1:s0) += X[i][f];
        eta[f] = fabs(s0/12 - s1/12) + 0.1;
    }

    vector<int> best(20, 1); double bestF=-1e9, bestAcc=0; int bestCnt=20;
    for (int it=1; it<=iters; it++) {
        vector<vector<int>> masks(15, vector<int>(20, 0)); vector<double> fs(15);
        for (int k=0; k<15; k++) {
            int sz = 3 + rand()%5; vector<bool> ch(20, false);
            for (int st=0; st<sz; st++) {
                double p[20]={0}, sum=0;
                for (int f=0;f<20;f++) if (!ch[f]) { p[f]=tau[f]*eta[f]; sum+=p[f]; }
                double r=rnd()*sum, cum=0; int pk=0;
                for (int f=0;f<20;f++) if (!ch[f]) { cum+=p[f]; pk=f; if (cum>=r) break; }
                ch[pk]=true; masks[k][pk]=1;
            }
            int c=0; double ac=evalFeat(masks[k], c); fs[k]=ac-0.015*c;
            if (fs[k]>bestF) { bestF=fs[k]; best=masks[k]; bestAcc=ac; bestCnt=c; }
        }
        for (int f=0;f<20;f++) tau[f]=max(0.05, 0.65*tau[f]);
        for (int k=0;k<15;k++) for (int f=0;f<20;f++) if (masks[k][f]) tau[f]+=max(0.01, fs[k])*0.2;
        if (it % 10 == 0 || it == iters) cout << "Iter " << it << " | Acc: " << bestAcc*100 << "% | Feats: " << bestCnt << "\n";
    }
    cout << "Selected: "; for (int f=0;f<20;f++) if (best[f]) cout << "F" << f << " ";
    cout << "\nAll 20 Acc: " << allAcc*100 << "% | Selected (" << bestCnt << ") Acc: " << bestAcc*100 << "%\n";
    return 0;
}
