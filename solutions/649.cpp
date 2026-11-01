#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<i64> x(n), y(n);
    unordered_map<i64, i64> cx, cy, cxy, csum;
    for (int i = 0; i < n; ++i) {
        cin >> x[i] >> y[i];
        ++cx[x[i]];
        ++cy[y[i]];
        ++cxy[x[i] - y[i]];
        ++csum[x[i] + y[i]];
    }
    i64 ans = 0;
    for (int i = 0; i < n; ++i) {
        ans += cx[x[i]] - 1;
        ans += cy[y[i]] - 1;
        ans += cxy[x[i] - y[i]] - 1;
        ans += csum[x[i] + y[i]] - 1;
    }
    cout << ans << endl;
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
