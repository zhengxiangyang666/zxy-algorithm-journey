#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 300005;
int a[MAXN];
i64 mn[MAXN][11], dp[MAXN][11];

void solve() {
    int n, k;
    cin >> n >> k;

    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        mn[i][0] = a[i];
    }

    for (int j = 1; j <= k; ++j) {
        for (int i = 1; i + j <= n; ++i) {
            mn[i][j] = min(mn[i][j - 1], (i64)a[i + j]);
        }
    }

    for (int j = 1; j <= k; ++j) {
        for (int i = 1; i + j <= n; ++i) {
            mn[i][j] *= (j + 1);
        }
    }

    for (int i = 1; i <= n; ++i) {
        dp[i][0] = dp[i - 1][0] + a[i];
        for (int j = 1; j <= k; ++j) {
            dp[i][j] = min(dp[i - 1][j] + a[i], dp[i][j - 1]);
            for (int h = 0; h < i && h <= j; ++h) {
                dp[i][j] = min(dp[i][j], dp[i - h - 1][j - h] + mn[i - h][h]);
            }
        }
    }

    cout << dp[n][k] << '\n';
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
