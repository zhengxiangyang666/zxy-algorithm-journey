#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 5005;

int n, m;
char a[MAXN], b[MAXN];
int dp[MAXN][MAXN];

void solve() {
    cin >> n >> m;
    cin >> (a + 1) >> (b + 1);

    int ans = 0;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            if (a[i] == b[j]) {
                dp[i][j] = dp[i - 1][j - 1] + 2;
            }
            dp[i][j] = max(dp[i][j], max(dp[i][j - 1], dp[i - 1][j]) - 1);
            ans = max(ans, dp[i][j]);
        }
    }
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
