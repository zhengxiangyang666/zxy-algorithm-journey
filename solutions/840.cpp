#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1000005;
const i64 NEG = -(1LL << 60);

int head[MAXN], to[MAXN * 2], nxt[MAXN * 2], tot;
i64 dp[MAXN][3];
int val[MAXN];
int n;

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs(int u, int f) {
    dp[u][0] = dp[u][1] = dp[u][2] = NEG;

    i64 sum0 = 0;
    vector<int> child;

    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f) continue;
        dfs(v, u);
        child.push_back(v);
        sum0 += dp[v][0];
    }

    dp[u][0] = max(dp[u][0], sum0);
    dp[u][1] = max(dp[u][1], sum0 + val[u]);
    dp[u][2] = max(dp[u][2], sum0 - val[u]);

    for (int v : child) {
        dp[u][0] = max(dp[u][0], sum0 - dp[v][0] + dp[v][1] - val[u]);
        dp[u][0] = max(dp[u][0], sum0 - dp[v][0] + dp[v][2] + val[u]);
        dp[u][1] = max(dp[u][1], sum0 - dp[v][0] + dp[v][1]);
        dp[u][2] = max(dp[u][2], sum0 - dp[v][0] + dp[v][2]);
    }

    i64 best1 = NEG, best2 = NEG;
    for (int v : child) {
        i64 c1 = -dp[v][0] + dp[v][1];
        i64 c2 = -dp[v][0] + dp[v][2];

        if (best2 != NEG)
            dp[u][0] = max(dp[u][0], sum0 + c1 + best2);
        if (best1 != NEG)
            dp[u][0] = max(dp[u][0], sum0 + c2 + best1);

        best1 = max(best1, c1);
        best2 = max(best2, c2);
    }
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> val[i];
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }
    dfs(1, 0);
    cout << dp[1][0] << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
