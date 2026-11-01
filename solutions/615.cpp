#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const i64 INF = (1LL << 60);

void solve() {
    int n, m;
    cin >> n >> m;

    vector<vector<i64>> a(n + 1, vector<i64>(m + 1));
    vector<int> p(n + 1, 0);

    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < m; ++j) cin >> a[i][j];
        string s;
        cin >> s;
        for (int k = 0; k < m; ++k) {
            if (s[k] == 'A') p[i] |= (1 << k);
        }
    }

    vector<vector<i64>> cost(m, vector<i64>(1 << m, 0));
    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < m; ++j) {
            cost[j][p[i]] += a[i][j];
        }
    }

    for (int bit = 0; bit < m; ++bit) {
        for (int mask = 0; mask < (1 << m); ++mask) {
            if ((mask & (1 << bit)) == 0) {
                for (int j = 0; j < m; ++j) {
                    cost[j][mask] += cost[j][mask | (1 << bit)];
                }
            }
        }
    }

    vector<i64> dp(1 << m, INF);
    dp[0] = 0;

    for (int mask = 0; mask < (1 << m); ++mask) {
        for (int i = 0; i < m; ++i) {
            if (mask & (1 << i)) continue;
            int nxt = mask | (1 << i);
            dp[nxt] = min(dp[nxt], dp[mask] + cost[i][mask]);
        }
    }

    cout << dp[(1 << m) - 1] << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 1;
    while (T--) {
        solve();
    }
    return 0;
}
