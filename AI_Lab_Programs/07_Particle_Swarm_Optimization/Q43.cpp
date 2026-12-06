// Q43: Neural Network Hyperparameter Optimization using PSO
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double rnd() { return (double)rand() / RAND_MAX; }
double sig(double x) { return 1.0 / (1.0 + exp(-max(-15.0, min(15.0, x)))); }

double evalNN(const vector<double>& p, const vector<double>& x1, const vector<double>& x2, const vector<int>& y) {
    int H = max(2, min(14, (int)round(p[1]))), batch = max(4, min(16, (int)round(p[2])));
    int epMax = (p[3] >= 1.5 ? 240 : 160);
    double lr = min(0.9, p[0] * (8.0 / batch)), b2 = 0;
    vector<double> w10(H), w11(H), b1(H, 0), w2(H);
    for (int j=0; j<H; j++) { w10[j]=0.6*sin(j+1); w11[j]=0.6*sin(2*(j+1)); w2[j]=0.6*cos(j+1); }

    for (int ep=0; ep<epMax; ep++) for (int s=0; s<32; s++) {
        vector<double> ho(H); double sum = b2;
        for (int j=0; j<H; j++) { ho[j]=sig(x1[s]*w10[j]+x2[s]*w11[j]+b1[j]); sum+=ho[j]*w2[j]; }
        double pr = sig(sum), dO = (y[s]-pr)*pr*(1-pr);
        for (int j=0; j<H; j++) {
            double dH = dO*w2[j]*ho[j]*(1-ho[j]);
            w2[j]+=lr*dO*ho[j]; w10[j]+=lr*dH*x1[s]; w11[j]+=lr*dH*x2[s]; b1[j]+=lr*dH;
        }
        b2 += lr*dO;
    }
    int ok = 0;
    for (int s=32; s<48; s++) {
        double sum = b2; for (int j=0; j<H; j++) sum += sig(x1[s]*w10[j]+x2[s]*w11[j]+b1[j])*w2[j];
        if ((sig(sum) >= 0.5 ? 1 : 0) == y[s]) ok++;
    }
    return ok / 16.0;
}

int main() {
    srand(42);
    int iters; cout << "Enter PSO iterations (or 1 for 10): "; cin >> iters; if (iters <= 1) iters = 10;
    vector<double> x1(48), x2(48); vector<int> y(48);
    for (int i=0;i<48;i++) { x1[i]=rnd()*2-1; x2[i]=rnd()*2-1; y[i]=(x1[i]*x1[i]+x2[i]*x2[i]<0.65); }

    double lo[4]={0.02,2,4,1}, hi[4]={0.6,14,16,2};
    double baseAcc = evalNN({0.02,2,16,1}, x1, x2, y), gbAcc = -1;
    const int SW = 12;
    vector<vector<double>> x(SW, vector<double>(4)), v(SW, vector<double>(4)), pb(SW, vector<double>(4));
    vector<double> pbA(SW), gb(4);
    for (int i=0;i<SW;i++) {
        for (int d=0;d<4;d++) { x[i][d]=lo[d]+rnd()*(hi[d]-lo[d]); v[i][d]=(rnd()*2-1)*0.15*(hi[d]-lo[d]); pb[i][d]=x[i][d]; }
        pbA[i]=evalNN(x[i],x1,x2,y); if (pbA[i]>gbAcc) { gbAcc=pbA[i]; gb=x[i]; }
    }
    cout << "Before PSO Accuracy: " << baseAcc*100 << "%\n";
    for (int it=1; it<=iters; it++) {
        for (int i=0;i<SW;i++) {
            for (int d=0;d<4;d++) {
                v[i][d] = 0.7*v[i][d] + 1.4*rnd()*(pb[i][d]-x[i][d]) + 1.4*rnd()*(gb[d]-x[i][d]);
                x[i][d] = max(lo[d], min(hi[d], x[i][d] + v[i][d]));
            }
            double ac = evalNN(x[i],x1,x2,y);
            if (ac > pbA[i]) { pbA[i]=ac; pb[i]=x[i]; if (ac>gbAcc) { gbAcc=ac; gb=x[i]; } }
        }
        cout << "Iter " << it << " | gBest Acc: " << gbAcc*100 << "%\n";
    }
    cout << "Best HP -> LR=" << gb[0] << ", Neurons=" << (int)round(gb[1])
         << ", Batch=" << (int)round(gb[2]) << ", Layers=" << (gb[3]>=1.5?2:1)
         << " | After PSO Acc: " << gbAcc*100 << "%\n";
    return 0;
}
