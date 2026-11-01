#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
void solve() {
    string a, b;
    cin >> a >> b;
    int n = a.length(), m = b.length();
    vector<int> pref1(n + 1, 0), pref2(m + 1, 0);
    for (int i = 0; i < n; ++i)
        pref1[i + 1] = (pref1[i] + a[i] - '0') % 10;
    for (int i = 0; i < m; ++i)
        pref2[i + 1] = (pref2[i] + b[i] - '0') % 10;
    if (pref1[n] != pref2[m]) {
        cout << -1 << endl;
        return;
    }
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            if (pref1[i] == pref2[j])
                dp[i][j] = max(dp[i][j], dp[i - 1][j - 1] + 1);
        }
    }

    cout << dp[n][m] << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while(t--)
    solve();
    return 0;
}
