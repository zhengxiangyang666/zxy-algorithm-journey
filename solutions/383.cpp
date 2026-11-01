#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    map<int, int> cntB;
    for (int i = 0; i < m; ++i) {
        int x;
        cin >> x;
        cntB[x]++;
    }

    map<int, int> cur;
    for (int i = 0; i < m; ++i) cur[a[i]]++;

    int same = 0;
    for (auto &p : cur) {
        same += min(p.second, cntB[p.first]);
    }

    int ans = (same >= k) ? 1 : 0;

    // 滑动窗口，左端点 l 从 1 到 n-m
    for (int l = 1; l + m - 1 < n; ++l) {
        int out = a[l - 1];
        int in = a[l + m - 1];

        // 移出 out
        same -= min(cur[out], cntB[out]);
        cur[out]--;
        same += min(cur[out], cntB[out]);

        // 移入 in
        same -= min(cur[in], cntB[in]);
        cur[in]++;
        same += min(cur[in], cntB[in]);

        if (same >= k) ans++;
    }

    cout << ans << '\n';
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
