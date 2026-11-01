#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
vector<int> g[MAXN];
int dep[MAXN], parent[MAXN];

void dfs1(int u, int fa) {
    parent[u] = fa;
    for (int v : g[u]) {
        if (v == fa) continue;
        dep[v] = dep[u] + 1;
        dfs1(v, u);
    }
}

void dfs2(int u, int fa) {
    for (int v : g[u]) {
        if (v == fa) continue;
        dep[v] = dep[u] + 1;
        dfs2(v, u);
    }
}

void solve() {
    int n, a, b;
    cin >> n >> a >> b;

    for (int i = 1; i <= n; ++i) g[i].clear();

    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    dep[a] = 0;
    dfs1(a, 0);

    int r = b;
    int steps = (dep[b] + 1) / 2;
    for (int i = 0; i < steps; ++i) r = parent[r];

    dep[r] = 0;
    dfs2(r, 0);

    i64 ans = 2LL * (n - 1) + dep[b];
    int mx = 0;
    for (int i = 1; i <= n; ++i) mx = max(mx, dep[i]);
    ans -= mx;

    cout << ans << endl;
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
