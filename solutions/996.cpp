#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200010;
const int MOD = 998244353;

int n;
int col[MAXN];
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], tot;
int sz[MAXN];
i64 pw2[MAXN], dp[MAXN];

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs(int u, int fa) {
    sz[u] = 1;
    i64 prod = 1;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        dfs(v, u);
        sz[u] += sz[v];
        prod = prod * dp[v] % MOD;
    }
    dp[u] = prod;
    if (col[u] == 1) dp[u] = (dp[u] + pw2[sz[u] - 1]) % MOD;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> col[i];
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }

    pw2[0] = 1;
    for (int i = 1; i <= n; ++i) pw2[i] = pw2[i - 1] * 2 % MOD;

    dfs(1, 0);
    cout << dp[1] << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
