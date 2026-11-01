#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1005;
vector<int> g[MAXN];
int dep[MAXN], a[MAXN];
bool dp[MAXN][MAXN], h[MAXN];
int depth, midep;

void dfs(int u, int fa) {
    dep[u] = dep[fa] + 1;
    depth = max(depth, dep[u]);
    if (g[u].empty()) {
        midep = min(midep, dep[u]);
    }
    for (int v : g[u]) {
        dfs(v, u);
    }
}

void solve() {
    int n, k;
    cin >> n >> k;

    for (int i = 0; i <= n; i++) {
        g[i].clear();
        a[i] = 0;
        h[i] = false;
        for (int j = 0; j <= n; j++) {
            dp[i][j] = false;
        }
    }
    depth = 0;
    midep = n + 1;
    dep[1] = 0;

    for (int i = 2; i <= n; i++) {
        int p;
        cin >> p;
        g[p].push_back(i);
    }

    dfs(1, 0);

    for (int i = 1; i <= n; i++) {
        a[dep[i]]++;
    }

    dp[0][0] = true;
    int ans = 0;
    int sum = 0;
    for (int i = 1; i <= depth; i++) {
        sum += a[i];
        for (int j = 0; j <= k; j++) {
            if (sum - j > n - k) continue;
            dp[i][j] = dp[i][j] || dp[i - 1][j];
            if (j - a[i] >= 0) {
                dp[i][j] = dp[i][j] || dp[i - 1][j - a[i]];
            }
            if (dp[i][j]) {
                h[i] = true;
            }
        }
        if (h[i]) {
            ans = max(ans, i);
        }
    }

    cout << min(ans, midep) << endl;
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
