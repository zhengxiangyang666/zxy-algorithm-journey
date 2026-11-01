#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
int head[MAXN], to[MAXN * 2], nxt[MAXN * 2], tot;
i64 peo[MAXN], h[MAXN], sz[MAXN], good[MAXN], bad[MAXN];

void add(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs1(int u, int p) {
    sz[u] = peo[u];
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == p) continue;
        dfs1(v, u);
        sz[u] += sz[v];
    }
}

bool dfs2(int u, int p) {
    if (abs(h[u]) > sz[u] || ((sz[u] + h[u]) & 1)) return false;
    good[u] = (sz[u] + h[u]) / 2;
    bad[u] = sz[u] - good[u];

    i64 sumb = 0;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == p) continue;
        if (!dfs2(v, u)) return false;
        sumb += good[v];
    }
    if (sumb > good[u]) return false;
    return true;
}

void solve() {
    int n;
    cin >> n;
    tot = 0;
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        cin >> peo[i];
    }
    for (int i = 1; i <= n; ++i) cin >> h[i];
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }

    dfs1(1, 0);
    bool ok = dfs2(1, 0);
    cout << (ok ? "YES" : "NO") << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
