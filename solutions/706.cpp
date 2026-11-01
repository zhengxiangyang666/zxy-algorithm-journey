#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const i64 INF = (i64)4e18;
void solve() {
    int n, l, k;
    cin >> n >> l >> k;
    vector<int> d(n + 1), a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> d[i];
    for (int i = 1; i <= n; ++i) cin >> a[i];
    vector<vector<i64>> dp(n + 1, vector<i64>(k + 1, INF));
    dp[1][0] = 0;  

    for (int i = 2; i <= n; ++i) {
        for (int j = 0; j <= min(i - 1, k); ++j) {
            for (int c = 0; c <= j; ++c) {
                int pre = i - c - 1;
                if (pre < 1) break;
                i64 cost = dp[pre][j - c] + 1LL * a[pre] * (d[i] - d[pre]);
                dp[i][j] = min(dp[i][j], cost);
            }
        }
    }

    i64 ans = INF;
    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j <= k; ++j) {
            if (dp[i][j] != INF) {
                ans = min(ans, dp[i][j] + 1LL * a[i] * (l - d[i]));
            }
        }
    }
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
