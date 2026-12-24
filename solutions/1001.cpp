#include <bits/stdc++.h>
using namespace std;
const int MAXN = 50005;
const int MAXM = 200010;
int head[MAXN], to[MAXM], nxt[MAXM], tot;
int n, m;
int indeg[MAXN];
bitset<MAXN> vis[MAXN];
void addEdge(int u, int v) { to[++tot] = v; nxt[tot] = head[u]; head[u] = tot; ++indeg[v]; }
int id(int a,int b){
    return (a-1)*m+b;
}
void topo() {
    queue<int> q;
    for (int i = 1; i <= n * m; ++i) {
        if (indeg[i] == 0) q.push(i);
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int i = head[u]; i; i = nxt[i]) {
            int v = to[i];
            vis[v] |= vis[u];
            if (--indeg[v] == 0) q.push(v);
        }
    }
}
void solve() {
    cin >> n >> m;
    tot = 0;
    memset(head, 0, sizeof(int) * (n * m + 1));
    for (int i = 1; i <= n * m; ++i) {
        indeg[i] = 0;
        vis[i].reset();
        vis[i][i] = 1;
    }
    vector<vector<char>>dir(n+1,vector<char>(m+1));
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            cin>>dir[i][j];
        }
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            char dx=dir[i][j];
            int ex=0, ey=0;
            if(dx=='U') ex=-1;
            else if(dx=='D') ex=1;
            else if(dx=='L') ey=-1;
            else ey=1;
            int x = i + ex, y = j + ey;
            while (x >= 1 && x <= n && y >= 1 && y <= m) {
                addEdge(id(x, y), id(i, j));
                if (dir[x][y] == dx) break;
                x += ex;
                y += ey;
            }
        }
    }
    topo();
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            int v = id(i, j);
            if (indeg[v] != 0) cout << "-1 ";
            else cout << vis[v].count() << ' ';
        }
        cout << '\n';
    }

}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
const int MAXN = 50005;
const int MAXM = 200010;
int head[MAXN], to[MAXM], nxt[MAXM], tot;
int n, m;
int col[MAXN];
int cnt, cyc;
vector<int> td;
void addEdge(int u, int v) { to[++tot] = v; nxt[tot] = head[u]; head[u] = tot; }
int id(int a,int b){
    return (a-1)*m+b;
}
void dfs(int u) {
    col[u] = 1;
    ++cnt;
    td.push_back(u);
    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i];
        if (col[v] == 1) {
            cyc = 1;
            return;
        }
        if (col[v] == 0) {
            dfs(v);
            if (cyc) return;
        }
    }
    col[u] = 2;
}
void solve() {
    cin >> n >> m;
    tot = 0;
    memset(head, 0, sizeof(int) * (n * m + 1));
    vector<vector<char>>dir(n+1,vector<char>(m+1));
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            cin>>dir[i][j];
        }
    }
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            char dx=dir[i][j];
            int ex=0, ey=0;
            if(dx=='U') ex=-1;
            else if(dx=='D') ex=1;
            else if(dx=='L') ey=-1;
            else ey=1;
            int x = i + ex, y = j + ey;
            while (x >= 1 && x <= n && y >= 1 && y <= m) {
                addEdge(id(i, j), id(x, y));
                if (dir[x][y] == dx) break;
                x += ex;
                y += ey;
            }
        }
    }
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            int s = id(i, j);
            cnt = 0;
            cyc = 0;
            td.clear();
            dfs(s);
            for (int u : td) col[u] = 0;
            if (cyc) cout << "-1 ";
            else cout << cnt << ' ';
        }
        cout << '\n';
    }
    
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
const int MAXN = 50005;
const int MAXM = 200010;
int headF[MAXN], toF[MAXM], nxtF[MAXM], totF;
int headR[MAXN], toR[MAXM], nxtR[MAXM], totR;
int n, m;
int indeg[MAXN];
int col[MAXN];
int cnt;
vector<int> td;

void addF(int u, int v) { toF[++totF] = v; nxtF[totF] = headF[u]; headF[u] = totF; }
void addR(int u, int v) { toR[++totR] = v; nxtR[totR] = headR[u]; headR[u] = totR; ++indeg[v]; }

int id(int a, int b) { return (a - 1) * m + b; }

void dfs(int u) {
    col[u] = 1;
    ++cnt;
    td.push_back(u);
    for (int i = headF[u]; i; i = nxtF[i]) {
        int v = toF[i];
        if (!col[v]) dfs(v);
    }
}

void solve() {
    cin >> n >> m;
    totF = totR = 0;
    memset(headF, 0, sizeof(int) * (n * m + 1));
    memset(headR, 0, sizeof(int) * (n * m + 1));
    for (int i = 1; i <= n * m; ++i) indeg[i] = 0;
    vector<vector<char>> dir(n + 1, vector<char>(m + 1));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) cin >> dir[i][j];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            char dx = dir[i][j];
            int ex = 0, ey = 0;
            if (dx == 'U') ex = -1;
            else if (dx == 'D') ex = 1;
            else if (dx == 'L') ey = -1;
            else ey = 1;
            int x = i + ex, y = j + ey;
            while (x >= 1 && x <= n && y >= 1 && y <= m) {
                addF(id(i, j), id(x, y));
                addR(id(x, y), id(i, j));
                if (dir[x][y] == dx) break;
                x += ex;
                y += ey;
            }
        }
    }
    queue<int> q;
    for (int i = 1; i <= n * m; ++i)
        if (indeg[i] == 0) q.push(i);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int i = headR[u]; i; i = nxtR[i]) {
            int v = toR[i];
            if (--indeg[v] == 0) q.push(v);
        }
    }
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            int s = id(i, j);
            if (indeg[s] != 0) {
                cout << "-1 ";
                continue;
            }
            cnt = 0;
            td.clear();
            dfs(s);
            for (int u : td) col[u] = 0;
            cout << cnt << ' ';
        }
        cout << '\n';
    }
}

int main() { ios::sync_with_stdio(false); cin.tie(nullptr); int T; cin >> T; while (T--) solve(); return 0; }
