#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int INF = 1e9;

void solve() {
    int n;
    string x, y;
    cin >> n >> x >> y;

    x = " " + x;
    y = " " + y;

    vector<vector<int>> dp(n + 1, vector<int>(2, INF));
    dp[0][0] = 0;
    dp[0][1] = INF;

    for (int i = 1; i <= n; ++i) {
        if (x[i] == '0' && y[i] == '0') {
            dp[i][0] = min(dp[i - 1][0], dp[i - 1][1] + 1);
            dp[i][1] = dp[i - 1][1] + 1;
        } else if (x[i] == '0' && y[i] == '1') {
            dp[i][0] = dp[i - 1][0] + 1;
            dp[i][1] = min(dp[i - 1][1], dp[i - 1][0] + 1);
        } else if (x[i] == '1' && y[i] == '0') {
            dp[i][0] = min(dp[i - 1][1], dp[i - 1][0] + 1);
            dp[i][1] = dp[i - 1][0] + 1;
        } else {
            dp[i][0] = dp[i - 1][1] + 1;
            dp[i][1] = min(dp[i - 1][0], dp[i - 1][1] + 1);
        }
    }

    cout << min(dp[n][0], dp[n][1]) << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}
