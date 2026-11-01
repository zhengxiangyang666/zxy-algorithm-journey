#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    int ans = 2e9;
    for (int mn = a[1] / k; mn <= a[1]; ++mn) {
        int mx = 0, mn_val = 2e9;
        for (int i = 1; i <= n; ++i) {
            int l = 1, r = k, p = 1;
            while (l <= r) {
                int mid = (l + r) >> 1;
                if (a[i] / mid < mn) r = mid - 1;
                else {
                    l = mid + 1;
                    p = mid;
                }
            }
            int cur = a[i] / p;
            mx = max(mx, cur);
            mn_val = min(mn_val, cur);
        }
        if (mn_val == mn) ans = min(ans, mx - mn);
    }
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
