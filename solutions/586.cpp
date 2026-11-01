#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= n; ++i) cin >> b[i];

    vector<i64> dp(n + 1, 0);
    i64 ans = 0;

    for (int i = 1; i <= n; ++i) {
        dp[0] += 1;

        if (a[i] == b[i]) {
            int x = a[i];
            dp[x] += dp[x - 1];
            dp[x - 1] = 0;
        } else {
            int u = a[i] - 1;
            int v = b[i] - 1;
            dp[u] = 0;
            dp[v] = 0;
        }

        i64 sum = 0;
        for (int j = 0; j <= n; ++j) sum += dp[j];
        ans += sum;
    }

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
