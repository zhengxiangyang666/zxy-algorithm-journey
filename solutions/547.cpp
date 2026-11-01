#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, m;
    cin >> n >> m;
    vector<vector<int>> a(n, vector<int>(m));
    vector<int> sum(n);
    int cnt = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> a[i][j];
            if (a[i][j] == 1) cnt++;
            sum[i] += a[i][j];
        }
    }
    if (cnt % n != 0) {
        cout << -1 << endl;
        return;
    }
    vector<vector<int>> choose(m);
    int cnt1 = cnt / n;
    for (int j = 0; j < m; j++) {
        for (int i = 0; i < n; i++) {
            if (a[i][j] == 1 && sum[i] > cnt1)
                choose[j].push_back(i);
        }
    }
    vector<tuple<int, int, int>> ans;
    for (int i = 0; i < n; i++) {
        if (sum[i] >= cnt1) continue;
        int diff = cnt1 - sum[i];
        int j = 0;
        while (diff > 0 && j < m) {
            if (a[i][j] == 0 && !choose[j].empty()) {
                int cur = choose[j].back();
                choose[j].pop_back();
                if (sum[cur] <= cnt1) {
                    continue;
                }
                diff--;
                ans.push_back({i, cur, j});
                sum[i]++;
                sum[cur]--;
                a[i][j] = 1;
                a[cur][j] = 0;
                j++;
            } else {
                j++;
            }
        }
    }
    cout << ans.size() << endl;
    for (auto [x, y, z] : ans) {
        cout << x + 1 << ' ' << y + 1 << ' ' << z + 1 << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
