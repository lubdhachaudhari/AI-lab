// Q56: Medical Image Segmentation using ACO (Otsu Quality)
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double rnd() { return (double)rand() / RAND_MAX; }

double otsu(const int hist[256], int t1, int t2) {
    if (t1 >= t2) return 0;
    double gM = 0, var = 0; for (int i=0;i<256;i++) gM += i * (hist[i] / 64.0);
    int b[4] = {0, t1+1, t2+1, 256};
    for (int c=0; c<3; c++) {
        double w=0, m=0; for (int i=b[c];i<b[c+1];i++) { double p=hist[i]/64.0; w+=p; m+=i*p; }
        if (w > 1e-9) var += w * pow(m/w - gM, 2);
    }
    return var;
}

int main() {
    srand(42);
    int img[8][8] = {
        {20,25,30,110,115,118,28,22},{22,108,115,122,125,112,105,25},
        {25,114,210,225,220,120,110,30},{28,118,228,240,232,215,116,24},
        {24,120,218,235,226,124,112,26},{21,110,116,122,118,114,108,20},
        {18,26,106,112,115,29,24,19},{22,24,28,32,25,22,20,18}
    };
    int hist[256]={0}; for (int r=0;r<8;r++) for (int c=0;c<8;c++) hist[img[r][c]]++;
    int dummy; cout << "Press 1 to run ACO Image Segmentation (8x8 sample): "; cin >> dummy;

    double tau1[23], tau2[23]; int cand[23];
    for (int i=0;i<23;i++) { cand[i]=20+i*10; tau1[i]=tau2[i]=1.0; }
    int bestT1=60, bestT2=160; double bestS = -1;

    for (int it=1; it<=30; it++) {
        int b1[15], b2[15]; double sc[15];
        for (int k=0; k<15; k++) {
            double s1=0, r1, c1=0; for (int i=0;i<21;i++) s1+=tau1[i]; r1=rnd()*s1;
            for (int i=0;i<21;i++) { c1+=tau1[i]; b1[k]=i; if (c1>=r1) break; }
            double s2=0, r2, c2=0; for (int i=b1[k]+2;i<23;i++) s2+=tau2[i]; r2=rnd()*s2;
            for (int i=b1[k]+2;i<23;i++) { c2+=tau2[i]; b2[k]=i; if (c2>=r2) break; }
            sc[k]=otsu(hist, cand[b1[k]], cand[b2[k]]);
            if (sc[k]>bestS) { bestS=sc[k]; bestT1=cand[b1[k]]; bestT2=cand[b2[k]]; }
        }
        for (int i=0;i<23;i++) { tau1[i]=max(0.05,0.65*tau1[i]); tau2[i]=max(0.05,0.65*tau2[i]); }
        for (int k=0;k<15;k++) { tau1[b1[k]]+=sc[k]/2000.0; tau2[b2[k]]+=sc[k]/2000.0; }
    }
    cout << "Optimal Thresholds: T1=" << bestT1 << ", T2=" << bestT2 << "\nSegmented:\n";
    for (int r=0;r<8;r++) { for (int c=0;c<8;c++) cout << (img[r][c]<=bestT1 ? ". " : (img[r][c]<=bestT2 ? "+ " : "# ")); cout << "\n"; }
    return 0;
}
