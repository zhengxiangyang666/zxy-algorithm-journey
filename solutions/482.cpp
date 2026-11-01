#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005;
const int MAXM = 400005;
int head[MAXN], to[MAXM], nxt[MAXM], edgeId[MAXM], tot;
int dp[MAXN];
void add(int u, int v, int id) {
    to[++tot] = v;
    edgeId[tot] = id;
    nxt[tot] = head[u];
    head[u] = tot;
}
void dfs(int u, int parent, int parentEdgeId) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e], id = edgeId[e];
        if (v == parent) continue;
        dp[v] = dp[u] + (id < parentEdgeId ? 1 : 0);
        dfs(v, u, id);
    }
}
void solve() {
    int n;
    cin >> n;
    tot = 0;
    for (int i = 1; i <= n; i++) head[i] = 0;
    for (int i = 1; i <= n - 1; i++) {
        int u, v;
        cin >> u >> v;
        add(u, v, i);
        add(v, u, i);
    }
    dp[1] = 1;  // 根节点视为第 1 轮
    dfs(1, 0, 0);
    int ans = 1;
    for (int i = 1; i <= n; i++) ans = max(ans, dp[i]);
    cout << ans << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
