// Q59: 6x6 Warehouse Robot Navigation using A* Search
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;

int main() {
    int grid[6][6]={{0,0,1,0,0,0},{0,1,1,0,1,0},{0,0,0,0,1,0},{1,1,0,1,1,0},{0,0,0,0,0,0},{0,1,1,0,1,0}};
    int sr=0, sc=0, gr=5, gc=5, mode;
    cout << "6x6 Warehouse A* (1=Built-in Grid, 2=Custom 6x6): ";
    if (!(cin >> mode) || (mode != 1 && mode != 2)) { cout << "Invalid.\n"; return 1; }
    if (mode == 2) {
        cout << "Enter 36 tokens (0, 1, S, G):\n";
        for (int r=0;r<6;r++) for (int c=0;c<6;c++) {
            char t; cin >> t;
            if (t=='S'||t=='s') { sr=r; sc=c; grid[r][c]=0; }
            else if (t=='G'||t=='g') { gr=r; gc=c; grid[r][c]=0; }
            else grid[r][c] = (t=='1' ? 1 : 0);
        }
    }

    int g[36], f[36], par[36], dr[4]={-1,1,0,0}, dc[4]={0,0,-1,1};
    bool vis[36]={false}; fill(g,g+36,1e9); fill(f,f+36,1e9); fill(par,par+36,-1);
    int sId=sr*6+sc, gId=gr*6+gc; g[sId]=0; f[sId]=abs(gr-sr)+abs(gc-sc);
    vector<int> open={sId}, closed;
    int it=0;

    while (!open.empty()) {
        int b=0; for (int i=1;i<(int)open.size();i++) if (f[open[i]]<f[open[b]]) b=i;
        int u=open[b]; open.erase(open.begin()+b); vis[u]=true; closed.push_back(u);
        if (u != gId) for (int d=0;d<4;d++) {
            int nr=u/6+dr[d], nc=u%6+dc[d], v=nr*6+nc;
            if (nr>=0&&nr<6&&nc>=0&&nc<6&&!grid[nr][nc]&&!vis[v]&&g[u]+1<g[v]) {
                g[v]=g[u]+1; f[v]=g[v]+abs(gr-nr)+abs(gc-nc); par[v]=u;
                if (find(open.begin(),open.end(),v)==open.end()) open.push_back(v);
            }
        }
        cout << "Iter " << ++it << " | Open: "; for (int o:open) cout << "("<<o/6<<","<<o%6<<",f="<<f[o]<<") ";
        cout << "| Closed: "; for (int c:closed) cout << "("<<c/6<<","<<c%6<<") "; cout << "\n";
        if (u == gId) break;
    }

    if (g[gId] >= 1e9) { cout << "No path found.\n"; return 0; }
    char disp[6][6]; for (int r=0;r<6;r++) for (int c=0;c<6;c++) disp[r][c]=grid[r][c]?'1':'0';
    for (int v=gId; v!=-1; v=par[v]) disp[v/6][v%6]='*'; disp[sr][sc]='S'; disp[gr][gc]='G';
    for (int r=0;r<6;r++) { for (int c=0;c<6;c++) cout << disp[r][c] << " "; cout << "\n"; }
    cout << "Optimal A* Cost: " << g[gId] << " steps\n";
    return 0;
}
