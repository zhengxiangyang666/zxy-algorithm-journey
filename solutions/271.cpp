#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        ll Ax, Ay, Bx, By;
        cin >> n >> Ax >> Ay >> Bx >> By;
        vector<ll> xs(n), ys(n);
        for (int i = 0; i < n; ++i) cin >> xs[i];
        for (int i = 0; i < n; ++i) cin >> ys[i];

        // 按 x 排序
        vector<pair<ll, ll>> pts;
        for (int i = 0; i < n; ++i) pts.emplace_back(xs[i], ys[i]);
        sort(pts.begin(), pts.end());

        // 构建组：每个组 (x, low, high)
        vector<ll> X, Low, High;
        X.push_back(Ax); Low.push_back(Ay); High.push_back(Ay); // 起点
        for (int i = 0; i < n; ) {
            ll x = pts[i].first;
            ll lo = pts[i].second, hi = pts[i].second;
            int j = i;
            while (j < n && pts[j].first == x) {
                lo = min(lo, pts[j].second);
                hi = max(hi, pts[j].second);
                ++j;
            }
            X.push_back(x); Low.push_back(lo); High.push_back(hi);
            i = j;
        }
        X.push_back(Bx); Low.push_back(By); High.push_back(By); // 终点

        int m = X.size();
        const ll INF = 1e18;
        vector<vector<ll>> dp(m, vector<ll>(2, INF)); // dp[i][0]停高点, dp[i][1]停低点
        dp[0][0] = dp[0][1] = 0; // 起点组

        for (int i = 1; i < m; ++i) {
            ll dx = X[i] - X[i-1];
            ll range = High[i] - Low[i];
            // 从上一组状态转移
            dp[i][0] = min(dp[i-1][0] + abs(High[i-1] - Low[i]),
                           dp[i-1][1] + abs(Low[i-1] - Low[i])) + dx + range;
            dp[i][1] = min(dp[i-1][0] + abs(High[i-1] - High[i]),
                           dp[i-1][1] + abs(Low[i-1] - High[i])) + dx + range;
        }

        cout << min(dp[m-1][0], dp[m-1][1]) << '\n';
    }
    return 0;
}
