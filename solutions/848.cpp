#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 3005;
const int MOD = 998244353;
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], tot;
int dep[MAXN], fac[MAXN];
i64 ans;
void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void init() {
    fac[0] = fac[1] = 1;
    for (int i = 2; i <= 3000; ++i) {
        fac[i] = 1LL * i * fac[i - 1] % MOD;
    }
}

void dfs(int u, int f) {
    dep[u] = dep[f] + 1;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f) continue;
        dfs(v, u);
    }
    if (dep[u] >= 2) {
        i64 val = fac[dep[u]] - 2LL * fac[dep[u] - 1] + fac[dep[u] - 2];
        val %= MOD;
        ans = (ans + val) % MOD;
    }
}

void solve() {
    cin >> n;
    tot = 0;
    for (int i = 1; i <= n; ++i) head[i] = 0;
    ans = 0;
    dep[0] = 0;

    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }

    for (int i = 1; i <= n; ++i) {
        dep[0] = 0;
        dfs(i, 0);
    }

    i64 inv2 = (MOD + 1) / 2;
    ans = ans * inv2 % MOD;
    ans = (ans + 1) % MOD;
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    init();

    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
