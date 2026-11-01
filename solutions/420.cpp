#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const i64 INF = (1LL << 62);

void solve() {
    int n, k;
    cin >> n >> k;
    vector<i64> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    if (k >= 3) {
        cout << 0 << '\n';
        return;
    }

    i64 ans = INF;

    if (k == 1) {
        for (int i = 0; i < n; ++i) {
            ans = min(ans, a[i]);
            for (int j = i + 1; j < n; ++j) {
                ans = min(ans, llabs(a[i] - a[j]));
            }
        }
    } else {
        sort(a.begin(), a.end());
        for (int i = 0; i < n; ++i) {
            ans = min(ans, a[i]);
            for (int j = i + 1; j < n; ++j) {
                i64 diff = a[j] - a[i];
                ans = min(ans, diff);
                int pos = lower_bound(a.begin(), a.end(), diff) - a.begin();
                if (pos < n) ans = min(ans, llabs(diff - a[pos]));
                if (pos > 0) ans = min(ans, llabs(diff - a[pos - 1]));
            }
        }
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
