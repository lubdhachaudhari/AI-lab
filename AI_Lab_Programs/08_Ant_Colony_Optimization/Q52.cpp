// Q52: Warehouse Robot 2D Grid Pathfinding using ACO
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
using namespace std;

double rnd() { return (double)rand() / RAND_MAX; }

int main() {
    srand(42);
    int grid[6][6]={{0,0,0,1,0,0},{1,1,0,1,0,1},{0,0,0,0,0,0},{0,1,1,1,0,0},{0,0,0,1,0,1},{0,1,0,0,0,0}};
    double tau[6][6]; for (int r=0;r<6;r++) for (int c=0;c<6;c++) tau[r][c]=(grid[r][c]?0:1);
    int dr[4]={-1,1,0,0}, dc[4]={0,0,-1,1};
    int iters; cout << "Enter ACO iterations (or 1 for 40): "; cin >> iters; if (iters <= 1) iters = 40;

    vector<pair<int,int>> best; int bestLen = 1e6;
    for (int it=1; it<=iters; it++) {
        vector<vector<pair<int,int>>> good;
        for (int k=0; k<25; k++) {
            bool vis[6][6]={false}; vis[0][0]=true; int r=0, c=0;
            vector<pair<int,int>> path={{0,0}};
            for (int st=0; st<40 && !(r==5 && c==5); st++) {
                double p[4]={0}, sum=0;
                for (int d=0;d<4;d++) {
                    int nr=r+dr[d], nc=c+dc[d];
                    if (nr>=0&&nr<6&&nc>=0&&nc<6&&!grid[nr][nc]&&!vis[nr][nc]) {
                        p[d]=tau[nr][nc]*pow(1.0/(hypot(5-nr,5-nc)+0.5), 2.5); sum+=p[d];
                    }
                }
                if (sum <= 0) break;
                double rv=rnd()*sum, cum=0; int ch=0;
                for (int d=0;d<4;d++) if (p[d]>0) { cum+=p[d]; ch=d; if (cum>=rv) break; }
                r+=dr[ch]; c+=dc[ch]; vis[r][c]=true; path.push_back({r,c});
            }
            if (r==5 && c==5) { good.push_back(path); if ((int)path.size()-1<bestLen) { bestLen=path.size()-1; best=path; } }
        }
        for (int r=0;r<6;r++) for (int c=0;c<6;c++) if (!grid[r][c]) tau[r][c]=max(0.05, 0.65*tau[r][c]);
        for (auto& pt : good) for (auto& cell : pt) tau[cell.first][cell.second] += 20.0/(pt.size()-1);
        if (it % 10 == 0 || it == iters) cout << "Iter " << it << " | Best Steps: " << bestLen << "\n";
    }
    char disp[6][6]; for (int r=0;r<6;r++) for (int c=0;c<6;c++) disp[r][c]=grid[r][c]?'#':'.';
    for (auto& cell : best) disp[cell.first][cell.second]='*'; disp[0][0]='S'; disp[5][5]='G';
    for (int r=0;r<6;r++) { for (int c=0;c<6;c++) cout << disp[r][c] << " "; cout << "\n"; }
    cout << "Shortest Path Steps: " << bestLen << "\n";
    return 0;
}
