#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    vector<int> dp(n + 1, n + 1);
    dp[n] = 0;

    for (int i = n - 1; i >= 0; --i) {
        dp[i] = dp[i + 1] + 1;

        int block_end = i + a[i] + 1;
        if (block_end <= n) {
            dp[i] = min(dp[i], dp[block_end]);
        }
    }

    cout << dp[0] << endl;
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
