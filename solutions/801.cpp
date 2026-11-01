#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1005;
const int MAXM = 105;
const int INF = 0x3f3f3f3f;

int n, m;
int a[MAXN], b[MAXN];
int dp[MAXN][MAXM];

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i] >> b[i];
    }

    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= m; ++j) {
            dp[i][j] = INF;
        }
    }
    dp[0][0] = 0;

    for (int i = 1; i <= n; ++i) {
        int x = a[i], y = b[i];
        int res = 0;
        for (int k = 0; k <= a[i] + b[i]; ++k) {
            for (int j = k; j <= m; ++j) {
                dp[i][j] = min(dp[i][j], dp[i - 1][j - k] + res);
            }
            if (x >= y) {
                res += y;
                --x;
            } else {
                res += x;
                --y;
            }
        }
    }

    if (dp[n][m] == INF) cout << -1 << endl;
    else cout << dp[n][m] << endl;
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
