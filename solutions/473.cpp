#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    const int NEG = -1e9;

    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];

        vector<int> dp(n + 1, 0);
        vector<int> best(n + 1, NEG);   // 颜色值范围 1..n

        for (int i = 1; i <= n; ++i) {
            int c = a[i - 1];
            dp[i] = dp[i - 1];
            if (best[c] != NEG) {
                dp[i] = max(dp[i], i + 1 + best[c]);
            }
            best[c] = max(best[c], dp[i - 1] - i);
        }

        cout << dp[n] << '\n';
    }

    return 0;
}
