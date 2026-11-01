#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
const int MAXC = 61;
const i64 INF = (i64)4e18;

int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], tot;
int n;
i64 val[MAXN];
i64 dp[MAXN][MAXC];
i64 pref[MAXN][MAXC], suff[MAXN][MAXC];

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs(int u, int fa) {
    dp[u][0] = dp[u][60] = INF;
    for (int i = 1; i < 60; ++i) dp[u][i] = val[u] * i;

    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        dfs(v, u);
        for (int i = 1; i < 60; ++i) {
            i64 mn = min(pref[v][i - 1], suff[v][i + 1]);
            dp[u][i] += mn;
        }
    }

    for (int i = 0; i < 61; ++i) pref[u][i] = suff[u][i] = dp[u][i];
    for (int i = 1; i <= 60; ++i)
        pref[u][i] = min(pref[u][i], pref[u][i - 1]);
    for (int i = 59; i >= 0; --i)
        suff[u][i] = min(suff[u][i], suff[u][i + 1]);
}

void solve() {
    cin >> n;
    tot = 0;
    for (int i = 1; i <= n; ++i) head[i] = 0;

    for (int i = 1; i <= n; ++i) cin >> val[i];
    for (int i = 2; i <= n; ++i) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }

    dfs(1, 1);

    i64 ans = INF;
    for (int i = 1; i < 60; ++i) ans = min(ans, dp[1][i]);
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
