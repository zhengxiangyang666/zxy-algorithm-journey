#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 505;
const i64 INF = (i64)4e18;

int n;
i64 a[MAXN];
i64 dp[MAXN][MAXN];
i64 ans[MAXN];

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        ans[i] = INF;
    }

    for (int i = 0; i <= n; ++i)
        for (int j = 0; j <= n; ++j)
            dp[i][j] = INF;

    dp[0][0] = 0;
    int mx = 0;

    for (int i = 1; i <= n; ++i) {
        mx = max(mx, (int)a[i]);
        if (mx == a[i] && dp[i - 1][0] == 0)
            dp[i][0] = 0;
        else
            dp[i][0] = INF;

        for (int k = 1; k <= n; ++k) {
            dp[i][k] = dp[i][k - 1];
            int curMin = a[i];
            bool flag = false;

            for (int j = i - 1; j >= 0; --j) {
                if (a[j] > curMin) flag = true;
                if (a[j] < a[i]) {
                    if (flag)
                        dp[i][k] = min(dp[i][k], dp[j][k - 1] + (i - j - 1));
                    else
                        dp[i][k] = min(dp[i][k], dp[j][k]);
                }
                curMin = min(curMin, (int)a[j]);
            }

            if (k != 0)
                ans[k] = min(ans[k], dp[i][k - 1] + n - i);
        }
    }
    for (int i = 1; i <= n; ++i) {
        cout << min(ans[i], dp[n][i]) << ' ';
    }
    cout << endl;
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
