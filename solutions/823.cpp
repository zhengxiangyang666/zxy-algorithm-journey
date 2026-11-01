#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 2005;
const int MAXM = 1000005;

int n, m, total;
char a[1005][1005];
int father[MAXN], sz[MAXN];
bool vis[MAXN][MAXN];
int head[MAXN], to[MAXM], nxt[MAXM], ecnt;
int deg[MAXN], val[MAXN];

void init() {
    for (int i = 1; i <= total; ++i) {
        father[i] = i;
        sz[i] = 1;
    }
}

int find(int x) {
    if (father[x] != x) father[x] = find(father[x]);
    return father[x];
}

void unite(int x, int y) {
    int fx = find(x), fy = find(y);
    if (fx == fy) return;
    if (sz[fx] < sz[fy]) swap(fx, fy);
    father[fy] = fx;
    sz[fx] += sz[fy];
}

void addEdge(int u, int v) {
    if (vis[u][v]) return;
    vis[u][v] = true;
    to[++ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
    deg[v]++;
}

void solve() {
    cin >> n >> m;
    total = n + m;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> a[i][j];

    init();

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (a[i][j] == '=')
                unite(i, n + j);

    for (int i = 0; i < MAXN; ++i) {
        head[i] = 0;
        deg[i] = 0;
        val[i] = 0;
        for (int j = 0; j < MAXN; ++j)
            vis[i][j] = false;
    }
    ecnt = 0;

    bool bad = false;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (a[i][j] == '>') {
                int u = find(i);
                int v = find(n + j);
                if (u == v) bad = true;
                else addEdge(v, u);
            } else if (a[i][j] == '<') {
                int u = find(i);
                int v = find(n + j);
                if (u == v) bad = true;
                else addEdge(u, v);
            }
        }
    }

    if (bad) {
        cout << "No" << endl;
        return;
    }

    queue<int> q;
    for (int i = 1; i <= total; ++i) {
        if (find(i) == i && deg[i] == 0) {
            q.push(i);
            val[i] = 1;
        }
    }

    int cnt = 0;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        ++cnt;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (--deg[v] == 0) {
                val[v] = val[u] + 1;
                q.push(v);
            }
        }
    }

    int repCnt = 0;
    for (int i = 1; i <= total; ++i)
        if (find(i) == i) ++repCnt;

    if (cnt != repCnt) {
        cout << "No" << endl;
        return;
    }

    cout << "Yes" << endl;
    for (int i = 1; i <= n; ++i) {
        if (i > 1) cout << ' ';
        cout << val[find(i)];
    }
    cout << endl;
    for (int i = 1; i <= m; ++i) {
        if (i > 1) cout << ' ';
        cout << val[find(n + i)];
    }
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
