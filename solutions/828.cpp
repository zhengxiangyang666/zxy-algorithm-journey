#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = 4e18;

void solve() {
    int n, k;
    cin >> n >> k;
    vector<ll> cold(k + 1), hot(k + 1);
    for (int i = 1; i <= k; i++) cin >> cold[i];
    for (int i = 1; i <= k; i++) cin >> hot[i];
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    // dp[i][j] 表示处理完前 i 个程序，一个 CPU 最后运行 a[i]，
    // 另一个 CPU 最后运行的程序类型为 j 时的最小完成时间。
    vector<vector<ll>> dp(n + 1, vector<ll>(k + 1, INF));

    // 初始状态：第一个程序冷启动，另一个 CPU 空闲
    dp[1][0] = cold[a[1]];

    for (int i = 1; i < n; i++) {
        int x = a[i + 1];       // 下一个要运行的程序类型
        int prev = a[i];        // 当前已运行完的最后一个程序类型

        // 选择一：放在运行 prev 的同一个 CPU 上
        ll cost1 = (x == prev) ? hot[x] : cold[x];
        for (int j = 0; j <= k; j++) {
            if (dp[i][j] >= INF) continue;
            dp[i + 1][j] = min(dp[i + 1][j], dp[i][j] + cost1);
        }

        // 选择二：放在另一个 CPU 上
        for (int j = 0; j <= k; j++) {
            if (dp[i][j] >= INF) continue;
            ll cost2 = (x == j) ? hot[x] : cold[x];
            // 另一个 CPU 最后运行的程序从 j 变为 x，原来运行 prev 的 CPU 保持不变
            // 所以新状态的第二维是 prev
            dp[i + 1][prev] = min(dp[i + 1][prev], dp[i][j] + cost2);
        }
    }

    ll ans = INF;
    for (int j = 0; j <= k; j++) {
        ans = min(ans, dp[n][j]);
    }
    cout << ans << '\n';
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
