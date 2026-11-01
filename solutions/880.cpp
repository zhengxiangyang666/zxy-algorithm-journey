#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1000009;
const int MOD = 998244353;

int n;
int a[MAXN], b[MAXN];
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], tot;
int fa[MAXN], sz[MAXN], f[MAXN];
i64 ans = 1;

void add(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

int find(int x) {
    if (fa[x] == x) return x;
    return fa[x] = find(fa[x]);
}

void dfs(int u) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f[u]) continue;
        f[v] = u;
        dfs(v);
    }
}

i64 power(i64 x, i64 y) {
    i64 res = 1;
    while (y) {
        if (y & 1) res = res * x % MOD;
        x = x * x % MOD;
        y >>= 1;
    }
    return res;
}

void solve() {
    cin >> n;
    for (int i = 1; i < n; ++i) cin >> a[i] >> b[i];

    tot = 0;
    for (int i = 1; i <= n; ++i) head[i] = 0;
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }

    for (int i = 1; i <= n; ++i) {
        fa[i] = i;
        sz[i] = 1;
    }

    dfs(1);

    for (int i = 1; i < n; ++i) {
        int x = find(a[i]);
        int y = find(b[i]);
        ans = ans * sz[x] % MOD * sz[y] % MOD;

        if (x == find(f[y])) {
            sz[x] += sz[y];
            fa[y] = x;
        } else if (y == find(f[x])) {
            sz[y] += sz[x];
            fa[x] = y;
        } else {
            cout << 0 << endl;
            return;
        }
    }

    cout << power(ans, MOD - 2) << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    while (t--) {
        solve();
    }
    return 0;
}
