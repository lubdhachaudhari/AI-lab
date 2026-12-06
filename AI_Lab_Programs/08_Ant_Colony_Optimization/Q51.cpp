// Q51: Manufacturing Job Scheduling using ACO (5 Machines, 10 Jobs)
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

int mach[10]={0,1,2,3,4,0,1,2,3,4}, pTime[10]={4,6,3,5,7,5,4,6,3,5}, pre[10]={-1,-1,0,1,-1,2,3,4,5,6};
double rnd() { return (double)rand() / RAND_MAX; }

int evalSeq(const vector<int>& seq) {
    int mF[5]={0}, jF[10]={0}, mk=0;
    for (int j : seq) {
        int r = (pre[j] == -1 ? 0 : jF[pre[j]]), st = max(r, mF[mach[j]]), fn = st + pTime[j];
        mF[mach[j]] = jF[j] = fn; mk = max(mk, fn);
    }
    return mk;
}

int main() {
    srand(42);
    int iters; cout << "Enter ACO iterations (or 1 for 40): "; cin >> iters; if (iters <= 1) iters = 40;
    double tau[10][10]; for (int i=0;i<10;i++) for (int j=0;j<10;j++) tau[i][j]=1.0;
    vector<int> best; int bestMk = 1e6;

    for (int it=1; it<=iters; it++) {
        vector<vector<int>> seqs(15); vector<int> mks(15);
        for (int k=0; k<15; k++) {
            vector<bool> done(10, false);
            for (int pos=0; pos<10; pos++) {
                double p[10]={0}, sum=0;
                for (int j=0;j<10;j++) if (!done[j] && (pre[j]==-1 || done[pre[j]])) {
                    p[j]=tau[pos][j]*pow(1.0/pTime[j], 1.5); sum+=p[j];
                }
                double r=rnd()*sum, cum=0; int ch=0;
                for (int j=0;j<10;j++) if (p[j]>0) { cum+=p[j]; ch=j; if (cum>=r) break; }
                done[ch]=true; seqs[k].push_back(ch);
            }
            mks[k]=evalSeq(seqs[k]); if (mks[k]<bestMk) { bestMk=mks[k]; best=seqs[k]; }
        }
        for (int i=0;i<10;i++) for (int j=0;j<10;j++) tau[i][j]=max(0.05, 0.6*tau[i][j]);
        for (int k=0;k<15;k++) for (int p=0;p<10;p++) tau[p][seqs[k][p]] += 40.0/mks[k];
        if (it % 10 == 0 || it == iters) cout << "Iter " << it << " | Best Makespan: " << bestMk << "\n";
    }
    cout << "Job Sequence: "; for (int j : best) cout << "J" << j+1 << " ";
    cout << "\nMin Completion Time: " << bestMk << " units\n";
    return 0;
}
