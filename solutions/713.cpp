#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    vector<pair<int, int>> ans(n);
    vector<int> unused;
    for (int i = 1; i <= n; ++i) unused.push_back(i);

    for (int x = n - 1; x >= 1; --x) {
        vector<int> pos(x, -1);
        for (int i = 0; i < (int)unused.size(); ++i) {
            int u = unused[i];
            int mod = (a[u] % x + x) % x;
            if (pos[mod] == -1) {
                pos[mod] = u;
            } else {
                ans[x] = {pos[mod], u};
                unused.erase(unused.begin() + i);
                break;
            }
        }
    }

    cout << "YES" << endl;
    for (int i = 1; i <= n - 1; ++i) {
        cout << ans[i].first << ' ' << ans[i].second << endl;
    }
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
