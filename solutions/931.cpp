#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 2000005;
int n;
vector<int> e[MAXN];
i64 deg[MAXN], cnt[MAXN], dp[MAXN], ans;
void dfs1(int u, int fa) {
    if (deg[u] == 1 && u != 1) cnt[u] = 1;
    for (int v : e[u]) {
        if (v == fa) continue;
        dfs1(v, u);
        cnt[u] += cnt[v];
    }
    if (fa) ans += cnt[u] % 2;
}

void dfs2(int u, int fa) {
    for (int v : e[u]) {
        if (v == fa) continue;
        dp[v] = dp[u] + (2 * (cnt[v] % 2) - 1);
        dfs2(v, u);
    }
}

void solve() {
    cin >> n;

    ans = 0;
    for (int i = 0; i <= n + 1; ++i) {
        deg[i] = 0;
        cnt[i] = 0;
        dp[i] = 0;
        e[i].clear();
    }

    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
        ++deg[u];
        ++deg[v];
    }

    dfs1(1, 0);
    dfs2(1, 0);

    if (deg[1] == 1) ++cnt[1];

    if (cnt[1] % 2 == 0) {Q
        cout << ans << endl;
        return;
    }
    i64 mx = -1e9;
    for (int i = 1; i <= n; ++i) {
        if (deg[i] == 1) mx = max(mx, dp[i]);
    }
    cout << ans - mx << endl;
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
