#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, m;
    cin >> n >> m;
    vector<i64> a(n + 1), b(m + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= m; ++i) cin >> b[i];

    if (n > 1) {
        sort(a.begin() + 2, a.begin() + n + 1, greater<i64>());
        int pos = lower_bound(a.begin() + 2, a.begin() + n + 1, a[1], greater<i64>()) - a.begin();
        n = pos - 1;
        sort(a.begin() + 2, a.begin() + n + 1, greater<i64>());
    }

    for (int i = 1; i <= m; ++i) {
        if (b[i] <= a[1]) {
            b[i] = 0;
        } else {
            int pos = upper_bound(a.begin() + 2, a.begin() + n + 1, b[i], greater<i64>()) - a.begin() - 2;
            b[i] = pos;
        }
    }

    sort(b.begin() + 1, b.begin() + m + 1);

    for (int k = 1; k <= m; ++k) {
        i64 ans = m / k;
        for (int i = k; i <= m; i += k) {
            ans += b[i];
        }
        cout << ans << (k == m ? '\n' : ' ');
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
