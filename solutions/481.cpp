#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int N = 200010;
const int MOD = 1e9 + 7;
int dp[N][64];
int n, k, a[N];
void solve() {
    cin >> n >> k;
    for (int i = 1; i <= n; i++) {
        memset(dp[i], 0, sizeof(dp[i]));
        cin >> a[i];
    }
    for (int i = 1; i <= n; i++) {
        dp[i][a[i]] = 1;
        for (int j = 0; j < 64; j++) {
            dp[i][j] = (dp[i][j] + dp[i - 1][j]) % MOD;
            dp[i][j & a[i]] = (dp[i][j & a[i]] + dp[i - 1][j]) % MOD;
        }
    }
    int res = 0;
    for (int i = 0; i < 64; i++) {
        int cnt = __builtin_popcount(i);
        if (cnt == k) res = (res + dp[n][i]) % MOD;
    }
    cout << res << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
