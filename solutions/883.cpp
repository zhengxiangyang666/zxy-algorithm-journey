#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1000005;
const int INF = 1000000000;

int cnt;
i64 d[MAXN];
int f[MAXN], dfn[MAXN], sz[MAXN];
vector<int> e[MAXN];

void dfs(int u, int f) {
    dfn[u] = ++cnt;
    sz[u] = 1;
    int in = INF, in2 = INF, sn = 0;
    for (int v : e[u]) {
        if (v == f) continue;
        dfs(v, u);
        sz[u] += sz[v];
        if (in > ::f[v]) {
            in2 = in;
            in = ::f[v];
            sn = v;
        } else if (in2 > ::f[v]) {
            in2 = ::f[v];
        }
    }
    for (int v : e[u]) {
        if (v == f) continue;
        if (v == sn) {
            d[v] += in2;
        } else {
            d[v] += in;
        }
    }
    ::f[u] = min(::f[u], in + in2);
}

void dfs2(int u, int f) {
    d[u] += d[f];
    for (int v : e[u]) {
        if (v == f) continue;
        dfs2(v, u);
    }
}

void solve() {
    int n, m;
    cin >> n >> m;
    cnt = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> f[i];
        d[i] = 0;
        e[i].clear();
    }
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1, 0);
    dfs2(1, 0);
    for (int i = 1; i <= m; ++i) {
        int u, v;
        cin >> u >> v;
        if (dfn[v] <= dfn[u] && dfn[u] < dfn[v] + sz[v]) {
            cout << d[u] - d[v] << endl;
        } else {
            cout << -1 << endl;
        }
    }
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
