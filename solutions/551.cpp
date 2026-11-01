#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<i64> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    i64 L = -1e18, R = 1e18;
    for (int i = 0; i < n - 1; ++i) {
        if (a[i] < a[i + 1]) {
            i64 mid = (a[i] + a[i + 1]) / 2;
            R = min(R, mid);
        } else if (a[i] > a[i + 1]) {
            i64 mid = (a[i] + a[i + 1] + 1) / 2;
            L = max(L, mid);
        }
    }

    if (L <= R) cout << L << '\n';
    else cout << -1 << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
