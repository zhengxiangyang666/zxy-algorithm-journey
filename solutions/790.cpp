#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 5005;
const i64 INF = (i64)4e18;

void solve() {
    int n;
    cin >> n;
    vector<int> zero, one;
    for (int i = 1; i <= n; ++i) {
        int x;
        cin >> x;
        if (x == 0) zero.push_back(i);
        else one.push_back(i);
    }
    int m = one.size();
    int k = zero.size();

    vector<vector<i64>> dp(m + 1, vector<i64>(k + 1, INF));
    for (int j = 0; j <= k; ++j) dp[0][j] = 0;

    for (int i = 1; i <= m; ++i) {
        for (int j = i; j <= k; ++j) {
            dp[i][j] = dp[i][j - 1];
            i64 cost = dp[i - 1][j - 1] + llabs(one[i - 1] - zero[j - 1]);
            if (cost < dp[i][j]) dp[i][j] = cost;
        }
    }

    cout << dp[m][k] << endl;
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
