#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int N = 200005;
int head[N], to[N << 1], nxt[N << 1], tot;
i64 l[N], r[N];
i64 dp[N][2];
int n;
void add(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}
void dfs(int u, int f) {
    dp[u][0] = dp[u][1] = 0;
    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i];
        if (v == f) continue;
        dfs(v, u);
        dp[u][0] += max(abs(l[u] - l[v]) + dp[v][0],
            abs(l[u] - r[v]) + dp[v][1]);
        dp[u][1] += max(abs(r[u] - l[v]) + dp[v][0],
            abs(r[u] - r[v]) + dp[v][1]);
    }
}
void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) head[i] = 0;
    tot = 0;

    for (int i = 1; i <= n; ++i) {
        cin >> l[i] >> r[i];
    }
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }
    dfs(1, 0);
    cout << max(dp[1][0], dp[1][1]) << endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
