#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 400005;

i64 n, m;
vector<i64> g[MAXN];
i64 vis[MAXN], ind[MAXN], dp[MAXN];

void solve() {
    cin >> n >> m;
    for (i64 i = 1; i <= n; i++)
        g[i].clear(), vis[i] = ind[i] = dp[i] = 0;
    for (i64 i = 1; i <= m; i++) {
        i64 u, v;
        cin >> u >> v;
        g[u].push_back(v);
    }

    // ① 从 1 出发能到的点
    queue<i64> q;
    q.push(1), vis[1] = 1;
    while (!q.empty()) {
        i64 u = q.front(); q.pop();
        for (auto v : g[u])
            if (!vis[v]) vis[v] = 1, q.push(v);
    }

    // ② 只数"能到的点之间"的入度
    for (i64 u = 1; u <= n; u++)
        if (vis[u])
            for (auto v : g[u])
                if (vis[v]) ++ind[v];

    // ③ Kahn 剥点（出队顺序就是拓扑序），顺手 dp 数路径
    queue<i64> t;
    for (i64 i = 1; i <= n; i++)
        if (vis[i] && ind[i] == 0) t.push(i);
    dp[1] = 1;
    while (!t.empty()) {
        i64 u = t.front(); t.pop();
        for (auto v : g[u]) {
            dp[v] = min(dp[v] + dp[u], (i64)2);
            if (--ind[v] == 0) t.push(v);
        }
    }

    // ④ ind 还剩 >0 的就是剥不掉的 = 从环能走到
    for (i64 i = 1; i <= n; i++) {
        if (!vis[i]) cout << "0 ";
        else if (ind[i] > 0) cout << "-1 ";
        else if (dp[i] >= 2) cout << "2 ";
        else cout << "1 ";
    }
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) solve();

    return 0;
}
