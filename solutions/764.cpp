#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, m;
    cin >> n >> m;

    vector<pair<int, int>> cat(m + 1);
    for (int i = 1; i <= m; ++i) {
        cin >> cat[i].first >> cat[i].second;
    }
    sort(cat.begin() + 1, cat.end());

    vector<int> diff(n + 3, 0);
    for (int i = 1; i <= m; ++i) {
        diff[cat[i].first]++;
        diff[cat[i].second + 1]--;
    }

    vector<int> lp(n + 2, 0);
    int j = 1;
    for (int i = 1; i <= n; ++i) {
        if (j > m) {
            lp[i] = i;
            continue;
        }
        if (i < cat[j].first) lp[i] = i;
        if (cat[j].first <= i && i <= cat[j].second) lp[i] = cat[j].first;
        while (j <= m && cat[j].second < i) ++j;
        if (j > m) lp[i] = i;
        else lp[i] = cat[j].first;
    }

    vector<vector<int>> dp(n + 2, vector<int>(2, 0));
    int cnt = 0;
    for (int i = 1; i <= n; ++i) {
        cnt += diff[i];
        dp[i][0] = max(dp[i - 1][0], dp[i - 1][1]);
        dp[i][1] = dp[lp[i]][0] + cnt;
    }

    cout << max(dp[n][0], dp[n][1]) << endl;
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
