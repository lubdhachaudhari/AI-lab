// Q33: Neural Network Hyperparameter Optimization using Genetic Algorithm
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

struct HP { double lr; int layers, neurons, batch; };
double sig(double x) { return 1.0 / (1.0 + exp(-max(-15.0, min(15.0, x)))); }

double evalNN(const HP& h, const vector<double>& x1, const vector<double>& x2, const vector<int>& y) {
    int H = h.neurons, epMax = (h.layers == 2 ? 240 : 160);
    double lr = min(0.9, h.lr * (8.0 / h.batch)), b2 = 0;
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
    int gens; cout << "Enter generations (or 1 for 10): "; cin >> gens; if (gens <= 1) gens = 10;
    vector<double> x1(48), x2(48); vector<int> y(48);
    for (int i=0;i<48;i++) { x1[i]=((double)rand()/RAND_MAX)*2-1; x2[i]=((double)rand()/RAND_MAX)*2-1; y[i]=(x1[i]*x1[i]+x2[i]*x2[i]<0.65); }

    double lrs[4]={0.02,0.1,0.25,0.45}; int ns[4]={2,4,8,12}, bs[3]={4,8,16};
    auto rndHP = [&]() { return HP{lrs[rand()%4], 1+rand()%2, ns[rand()%4], bs[rand()%3]}; };
    HP best = {0.02, 1, 2, 16}; double baseAcc = evalNN(best, x1, x2, y), bestAcc = baseAcc;
    cout << "Baseline Accuracy: " << baseAcc*100 << "%\n";

    vector<HP> pop(12); for (auto& p : pop) p = rndHP();
    for (int g=1; g<=gens; g++) {
        vector<double> ac(12);
        for (int i=0;i<12;i++) { ac[i]=evalNN(pop[i],x1,x2,y); if (ac[i]>bestAcc) { bestAcc=ac[i]; best=pop[i]; } }
        cout << "Gen " << g << " | Best Acc: " << bestAcc*100 << "%\n";
        vector<HP> np = {best};
        while ((int)np.size() < 12) {
            int p1=rand()%12, p2=rand()%12;
            HP ch = {rand()%2?pop[p1].lr:pop[p2].lr, rand()%2?pop[p1].layers:pop[p2].layers,
                     rand()%2?pop[p1].neurons:pop[p2].neurons, rand()%2?pop[p1].batch:pop[p2].batch};
            if (rand()%3 == 0) ch = rndHP();
            np.push_back(ch);
        }
        pop = np;
    }
    cout << "Best HP -> LR=" << best.lr << ", Layers=" << best.layers << ", Neurons=" << best.neurons
         << ", Batch=" << best.batch << " | Val Acc: " << bestAcc*100 << "%\n";
    return 0;
}
