// Q46: Medical Image Segmentation using PSO (Multi-level Otsu Thresholding)
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <algorithm>
using namespace std;

double rnd() { return (double)rand() / RAND_MAX; }

double otsu(const int hist[256], int t1, int t2) {
    if (t1 > t2) swap(t1, t2);
    if (t1 < 1 || t2 >= 255 || t2 - t1 < 2) return 0;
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
    int dummy; cout << "Press 1 to run PSO Image Segmentation (8x8 sample): "; cin >> dummy;

    const int SW = 20;
    vector<vector<double>> x(SW, vector<double>(2)), v(SW, vector<double>(2)), pb(SW, vector<double>(2));
    vector<double> pbV(SW), gb(2); double gbV = -1;
    for (int i=0;i<SW;i++) {
        x[i]={20+rnd()*100, 130+rnd()*100}; v[i]={rnd()*16-8, rnd()*16-8}; pb[i]=x[i];
        pbV[i]=otsu(hist, (int)x[i][0], (int)x[i][1]); if (pbV[i]>gbV) { gbV=pbV[i]; gb=x[i]; }
    }
    for (int it=1; it<=40; it++) {
        for (int i=0;i<SW;i++) {
            for (int d=0;d<2;d++) {
                v[i][d]=0.7*v[i][d]+1.5*rnd()*(pb[i][d]-x[i][d])+1.5*rnd()*(gb[d]-x[i][d]);
                x[i][d]=max(1.0, min(254.0, x[i][d]+v[i][d]));
            }
            double val=otsu(hist, (int)x[i][0], (int)x[i][1]);
            if (val>pbV[i]) { pbV[i]=val; pb[i]=x[i]; if (val>gbV) { gbV=val; gb=x[i]; } }
        }
    }
    int T1 = min((int)gb[0], (int)gb[1]), T2 = max((int)gb[0], (int)gb[1]);
    cout << "Optimal Thresholds: T1=" << T1 << ", T2=" << T2 << " (Otsu Variance=" << gbV << ")\nSegmented:\n";
    for (int r=0;r<8;r++) { for (int c=0;c<8;c++) cout << (img[r][c]<=T1 ? ". " : (img[r][c]<=T2 ? "+ " : "# ")); cout << "\n"; }
    return 0;
}
