#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 2005;
const int MOD = 998244353;
int n, m, d;
char a[MAXN][MAXN];
int dp[MAXN][MAXN][3];
int sum[MAXN][MAXN][3];
void solve() {
    cin >> n >> m >> d;
    for (int i = 1; i <= n; ++i) {
        string s;
        cin >> s;
        for (int j = 1; j <= m; ++j) {
            a[i][j] = s[j - 1];
        }
    }
    int H = 0;
    if (d >= 1) H = (int)sqrt(1LL * d * d - 1);
    memset(dp, 0, sizeof(dp));
    memset(sum, 0, sizeof(sum));
    for (int j = 1; j <= m; ++j) {
        if (a[n][j] == 'X') dp[n][j][1] = 1;
        else dp[n][j][1] = 0;
    }
    for (int j = 1; j <= m; ++j) {
        if (a[n][j] != 'X') continue;
        int l = max(1, j - d);
        int r = min(m, j + d);
        int total = 0;
        for (int k = l; k <= r; ++k) {
            if (k == j) continue;
            total = (total + dp[n][k][1]) % MOD;
        }
        dp[n][j][2] = total;
    }
    for (int j = 1; j <= m; ++j) {
        sum[n][j][1] = (sum[n][j - 1][1] + dp[n][j][1]) % MOD;
        sum[n][j][2] = (sum[n][j - 1][2] + dp[n][j][2]) % MOD;
    }

    for (int i = n - 1; i >= 1; --i) {
        for (int j = 1; j <= m; ++j) {
            if (a[i][j] != 'X') continue;
            int l = max(1, j - H);
            int r = min(m, j + H);
            int val1 = (sum[i + 1][r][1] - sum[i + 1][l - 1][1] + MOD) % MOD;
            int val2 = (sum[i + 1][r][2] - sum[i + 1][l - 1][2] + MOD) % MOD;
            dp[i][j][1] = (val1 + val2) % MOD;
        }
        for (int j = 1; j <= m; ++j) {
            sum[i][j][1] = (sum[i][j - 1][1] + dp[i][j][1]) % MOD;
        }
        for (int j = 1; j <= m; ++j) {
            if (a[i][j] != 'X') continue;
            int l = max(1, j - d);
            int r = min(m, j + d);
            int total = 0;
            for (int k = l; k <= r; ++k) {
                if (k == j) continue;
                total = (total + dp[i][k][1]) % MOD;
            }
            dp[i][j][2] = total;
        }
        for (int j = 1; j <= m; ++j) {
            sum[i][j][2] = (sum[i][j - 1][2] + dp[i][j][2]) % MOD;
        }
    }
    int ans = (sum[1][m][1] + sum[1][m][2]) % MOD;
    cout << ans << '\n';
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
