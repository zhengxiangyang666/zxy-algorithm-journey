#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MAXK = 21;

int T, n, k;
i64 x;
i64 a[MAXN], dp[MAXN][MAXK];
i64 ans;

void solve() {
    cin >> n >> k >> x;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        a[i] -= x;
    }
    ans = 0;
    for (int i = 1; i <= n; ++i) {
        dp[i][0] = max(dp[i - 1][0] + a[i], 0LL);
        if (i <= n - k) ans = max(ans, dp[i][0]);
        for (int j = 1; j <= k; ++j) {
            if (i < j) continue;
            if (i == j) {
                dp[i][j] = max(dp[i - 1][j - 1] + a[i] + x * 2, 0LL);
            }
            else {
                dp[i][j] = max({ dp[i - 1][j - 1] + a[i] + x * 2,
                                dp[i - 1][j] + a[i],
                                0LL });
            }
            if (i <= n - (k - j)) ans = max(ans, dp[i][j]);
        }
    }

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
