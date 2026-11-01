#include <bits/stdc++.h>
using namespace std;

const int MAXN = 300005;
int dp[MAXN][3];
int a[MAXN];

int calc(int x, int y) {
    return x < y ? 1 : (x == y ? 0 : -1);
}

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    dp[0][1] = dp[0][2] = 0xc0c0c0c0;
    for (int i = 1; i <= n; ++i) {
        dp[i][0] = calc(dp[i - 1][0], a[i]);
        dp[i][1] = max(dp[i - 1][0], dp[i - 1][1]);
        dp[i][2] = max(calc(dp[i - 1][1], a[i]), calc(dp[i - 1][2], a[i]));
    }
    cout << max(dp[n][1], dp[n][2]) << endl;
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
