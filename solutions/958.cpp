#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 100005;
const int MAXP = 20;
const int MOD = 998244353;
int n, q;
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], tot;
int dep[MAXN], fa[MAXN];
int stjump[MAXN][MAXP];
int f[MAXN], sf[MAXN], up[MAXN];
int ch[MAXN], pre[MAXN], suf[MAXN];
int addmod(int x, int y) {
    return x + y >= MOD ? x + y - MOD : x + y;
}
int submod(int x, int y) {
    return x - y < 0 ? x - y + MOD : x - y;
}
void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}
void dfs1(int u) {
    stjump[u][0] = fa[u];
    for (int p = 1; p < MAXP; ++p) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        dep[v] = dep[u] + 1;
        dfs1(v);
    }
}
void dfs3(int u) {
    f[u] = 1;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        dfs3(v);
        f[u] = (i64)f[u] * addmod(f[v], 1) % MOD;
    }
}
void dfs4(int u) {
    sf[u] = addmod(f[u], sf[fa[u]]);
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        dfs4(v);
    }
}
void dfs5(int u) {
    int cnt = 0;
    for (int e = head[u]; e; e = nxt[e]) {
        ch[++cnt] = to[e];
    }
    pre[0] = 1;
    for (int i = 1; i <= cnt; ++i) {
        pre[i] = (i64)pre[i - 1] * addmod(f[ch[i]], 1) % MOD;
    }
    suf[cnt + 1] = 1;
    for (int i = cnt; i >= 1; --i) {
        suf[i] = (i64)suf[i + 1] * addmod(f[ch[i]], 1) % MOD;
    }
    for (int i = 1; i <= cnt; ++i) {
        int v = ch[i];
        up[v] = addmod((i64)up[u] * pre[i - 1] % MOD * suf[i + 1] % MOD, 1);
    }
    for (int e = head[u]; e; e = nxt[e]) {
        dfs5(to[e]);
    }
}
int lca(int x, int y) {
    if (dep[x] < dep[y]) swap(x, y);
    int diff = dep[x] - dep[y];
    for (int p = MAXP - 1; p >= 0; --p) {
        if ((diff >> p) & 1) x = stjump[x][p];
    }
    if (x == y) return x;
    for (int p = MAXP - 1; p >= 0; --p) {
        if (stjump[x][p] != stjump[y][p]) {
            x = stjump[x][p];
            y = stjump[y][p];
        }
    }
    return fa[x];
}

void solve() {
    cin >> n >> q;

    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        for (int p = 0; p < MAXP; ++p) stjump[i][p] = 0;
    }
    tot = 0;

    for (int i = 2; i <= n; ++i) {
        int x;
        cin >> x;
        fa[i] = x;
        addEdge(x, i);
    }

    dep[1] = 1;
    dfs1(1);
    dfs3(1);
    dfs4(1);

    up[1] = 1;
    dfs5(1);

    while (q--) {
        int u, v;
        cin >> u >> v;
        int p = lca(u, v);
        int gp = (i64)f[p] * up[p] % MOD;
        int ans = addmod(gp, addmod(submod(sf[u], sf[p]), submod(sf[v], sf[p])));
        cout << ans << endl;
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
