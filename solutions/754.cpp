#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 105;
const int MAXM = 105;
const i64 INF = (i64)4e18;

int n, m;
i64 k;
int a[MAXN][MAXM];
i64 dp[MAXN][MAXM][MAXM];

void solve() {
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            cin >> a[i][j];

    for (int i = 0; i <= n; ++i)
        for (int j = 0; j <= m; ++j)
            for (int t = 0; t < m; ++t)
                dp[i][j][t] = INF;

    for (int t = 0; t < m; ++t) {
        int col = (1 - 1 + t) % m;
        dp[1][1][t] = k * t + a[1][col + 1];
    }

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            for (int t = 0; t < m; ++t) {
                i64 cur = dp[i][j][t];
                if (j < m) {
                    int col = (j - 1 + t) % m;
                    dp[i][j + 1][t] = min(dp[i][j + 1][t], cur + a[i][col + 1]);
                }

                if (i < n) {
                    for (int t2 = 0; t2 < m; ++t2) {
                        int col = (j - 1 + t2) % m;
                        dp[i + 1][j][t2] = min(dp[i + 1][j][t2], cur + k * t2 + a[i + 1][col + 1]);
                    }
                }
            }
        }
    }

    i64 ans = INF;
    for (int t = 0; t < m; ++t)
        ans = min(ans, dp[n][m][t]);
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
