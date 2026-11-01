#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<long long> a(n), c(n);
        for (int i = 0; i < n; ++i) cin >> a[i];
        for (int i = 0; i < n; ++i) cin >> c[i];

        vector<long long> dp(n);
        long long total = 0;
        for (int i = 0; i < n; ++i) {
            total += c[i];
            dp[i] = c[i];  // 只保留自己
            for (int j = 0; j < i; ++j) {
                if (a[j] <= a[i]) {
                    dp[i] = max(dp[i], dp[j] + c[i]);
                }
            }
        }

        long long maxKeep = dp[0];
        for (int i = 1; i < n; ++i) {
            if (dp[i] > maxKeep) maxKeep = dp[i];
        }

        long long ans = total - maxKeep;
        cout << ans << '\n';
    }
    return 0;
}
