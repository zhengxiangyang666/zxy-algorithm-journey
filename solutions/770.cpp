#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXB = 60;
i64 pow2[MAXB + 1];
i64 dp[MAXB + 1][MAXB + 1];
void preprocess() {
    pow2[0] = 1;
    for (int i = 1; i <= MAXB; ++i) pow2[i] = pow2[i - 1] * 2;
    for (int i = 0; i <= MAXB; ++i)
        for (int j = 0; j <= MAXB; ++j)
            dp[i][j] = (i64)4e18;
    dp[0][0] = 0;
    for (int k = 1; k <= MAXB; ++k) {
        for (int i = MAXB; i >= 0; --i) {
            for (int j = MAXB; j >= 0; --j) {
                if (i >= k && dp[i - k][j] != (i64)4e18)
                    dp[i][j] = min(dp[i][j], dp[i - k][j] + pow2[k]);
                if (j >= k && dp[i][j - k] != (i64)4e18)
                    dp[i][j] = min(dp[i][j], dp[i][j - k] + pow2[k]);
            }
        }
    }
}

void solve() {
    i64 x, y;
    cin >> x >> y;

    i64 ans = (i64)4e18;
    for (int i = 0; i <= MAXB; ++i) {
        for (int j = 0; j <= MAXB; ++j) {
            if ((x >> i) == (y >> j)) {
                ans = min(ans, dp[i][j]);
            }
        }
    }
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    preprocess();

    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
