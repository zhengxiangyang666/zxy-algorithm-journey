#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MAXM = MAXN * 2;

int head[MAXN], to[MAXM], nxt[MAXM], tot;
int a[MAXN], dep[MAXN];
i64 s[MAXN], total[MAXN], f[MAXN];

void add(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs(int u, int fa) {
    s[u] = a[u];
    i64 maxn = 0;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        dfs(v, u);
        f[u] = max(f[u], f[v]);
        f[u] = max(f[u], maxn * (dep[v] + 1));
        f[u] = max(f[u], dep[u] * s[v]);
        dep[u] = max(dep[u], dep[v] + 1);
        maxn = max(maxn, s[v]);
        s[u] += s[v];
        total[u] += total[v] + s[v];
    }
}

void solve() {
    int n;
    cin >> n;
    tot = 0;
    for (int i = 1; i <= n; i++) {
        head[i] = 0;
        dep[i] = 0;
        s[i] = 0;
        total[i] = 0;
        f[i] = 0;
    }
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }
    dfs(1, 0);
    for (int i = 1; i <= n; i++) {
        cout << total[i] + f[i] << (i == n ? '\n' : ' ');
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
