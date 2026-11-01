#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1); // 1-indexed
    for (int i = 1; i <= n; ++i) cin >> a[i];

    vector<int> dp(n + 2, 0);
    dp[0] = 1; // 空前缀
    // 第1个人诚实必须 a[1]==0
    if (a[1] == 0) dp[1] = 1;
    else dp[1] = 0;

    for (int i = 2; i <= n; ++i) {
        // 第i个人诚实，且i-1诚实
        if (a[i] == a[i-1]) {
            dp[i] = (dp[i] + dp[i-1]) % MOD;
        }
        // 第i个人诚实，且i-1说谎（则i-2诚实）
        if (a[i] == a[i-2] + 1) {
            dp[i] = (dp[i] + dp[i-2]) % MOD;
        }
    }

    int ans = (dp[n] + dp[n-1]) % MOD; // 最后一人诚实 或 最后一人说谎（此时n-1诚实）
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
