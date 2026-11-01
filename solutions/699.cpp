#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
const int MAXM = 200005;
const int MOD = 1e9 + 7;

int head[MAXN], to[MAXM], nxt[MAXM], e;
int sz[MAXN】；
int n, m;
i64 p[MAXN];
i64 cnt[MAXM];

void addEdge(int u, int v) {
    to[++e] = v;
    nxt[e] = head[u];
    head[u] = e;
}

void dfs(int u, int f) {
    sz[u] = 1;

    for (int edge = head[u]; edge; edge = nxt[edge]) {
        int v = to[edge];
        if (v == f) continue;
        dfs(v, u);
        sz[u] += sz[v];
        cnt[edge] = 1LL * sz[v] * (n - sz[v]);
    }
}

void solve() {
    cin >> n;
    e = 0;
    for (int i = 1; i <= n; ++i) head[i] = 0;
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }
    cin >> m;
    for (int i = 0; i < m; ++i) cin >> p[i];

    dfs(1, 0);

    sort(cnt + 1, cnt + e + 1, greater<i64>());
    sort(p, p + m, greater<i64>());

    if (m < n - 1) {
        for (int i = m; i < n - 1; ++i) p[i] = 1;
        m = n - 1;
    } else if (m > n - 1) {
        int keep = m - (n - 1) + 1;
        i64 merged = 1;
        for (int i = 0; i < keep; ++i) merged = merged * p[i] % MOD;
        p[0] = merged;
        for (int i = keep; i < m; ++i) p[i - keep + 1] = p[i];
        m = n - 1;
    }
    sort(p, p + m, greater<i64>());

    i64 ans = 0;
    for (int i = 0; i < n - 1; ++i) {
        ans = (ans + cnt[i + 1] % MOD * (p[i] % MOD)) % MOD;
    }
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
