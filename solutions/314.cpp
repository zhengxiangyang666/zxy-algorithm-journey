#include <bits/stdc++.h>
using namespace std;
const int MOD = 998244353;

int main() {
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        vector<vector<int>> dp(n + 1, vector<int>(4, 0));
        dp[0][0] = 1;
        for (int i = 1; i <= n; ++i) {
            int x; cin >> x;
            for (int j = 0; j < 4; ++j) dp[i][j] = dp[i-1][j]; // 不选
            if (x == 1) {
                dp[i][1] = (dp[i][1] + dp[i-1][0]) % MOD;
            } else if (x == 2) {
                dp[i][2] = (dp[i][2] + dp[i-1][1]) % MOD;
                dp[i][2] = (dp[i][2] + dp[i-1][2]) % MOD;
            } else {
                dp[i][3] = (dp[i][3] + dp[i-1][2]) % MOD;
            }
        }
        cout << dp[n][3] << '\n';
    }
    return 0;
}
