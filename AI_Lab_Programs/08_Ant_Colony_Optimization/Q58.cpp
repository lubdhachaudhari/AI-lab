// Q58: Examination Timetable Optimization using ACO (10 Subjects, 15 Slots)
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double rnd() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    int conf[10][10]={0};
    auto addC=[&](int a,int b,int w){ conf[a][b]=conf[b][a]=w; };
    addC(0,1,30); addC(0,4,45); addC(1,2,40); addC(2,3,35); addC(3,5,30);
    addC(4,9,35); addC(5,6,20); addC(6,7,30); addC(7,8,25); addC(8,9,20);

    int iters; cout << "Enter ACO iterations (or 1 for 40): "; cin >> iters; if (iters <= 1) iters = 40;
    double tau[10][15]; for (int s=0;s<10;s++) for (int t=0;t<15;t++) tau[s][t]=1.0;
    vector<int> best(10, 0); int bestConf = 1e6;

    for (int it=1; it<=iters; it++) {
        vector<vector<int>> tts(15, vector<int>(10)); vector<int> cs(15, 0);
        for (int k=0; k<15; k++) {
            for (int s=0; s<10; s++) {
                double p[15]={0}, sum=0;
                for (int t=0; t<15; t++) {
                    int lc=0; for (int pr=0;pr<s;pr++) if (tts[k][pr]==t) lc+=conf[s][pr];
                    p[t] = tau[s][t] * pow(1.0/(1.0 + lc*10.0), 2.0); sum += p[t];
                }
                double r=rnd()*sum, cum=0; int ch=0;
                for (int t=0;t<15;t++) { cum+=p[t]; ch=t; if (cum>=r) break; }
                tts[k][s] = ch;
            }
            for (int i=0;i<10;i++) for (int j=i+1;j<10;j++) if (tts[k][i]==tts[k][j]) cs[k]+=conf[i][j];
            if (cs[k] < bestConf) { bestConf=cs[k]; best=tts[k]; }
        }
        for (int s=0;s<10;s++) for (int t=0;t<15;t++) tau[s][t]=max(0.05, 0.65*tau[s][t]);
        for (int k=0;k<15;k++) for (int s=0;s<10;s++) tau[s][tts[k][s]] += 10.0/(1.0 + cs[k]);
        if (it % 10 == 0 || it == iters) cout << "Iter " << it << " | Conflicts: " << bestConf << "\n";
    }
    for (int s=0;s<10;s++) cout << "Subj " << s+1 << " -> Day " << best[s]/3+1 << ", Slot " << best[s]%3+1 << "\n";
    cout << "Total Conflicting Students: " << bestConf << "\n";
    return 0;
}
