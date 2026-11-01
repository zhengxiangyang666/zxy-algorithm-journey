#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

i64 gcdll(i64 a, i64 b) {
    return b ? gcdll(b, a % b) : a;
}

void solve() {
    int n;
    i64 k;
    cin >> n >> k;
    vector<i64> a(n);
    i64 g = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        g = gcdll(g, a[i]);
    }

    if (g == 0) {
        cout << k << '\n';
        return;
    }

    if (n == 1) {
        i64 x = a[0];
        if (k - 1 < x) cout << k - 1 << '\n';
        else cout << k << '\n';
        return;
    }

    i64 M = 1LL * (n - 1) * g;
    i64 D = 1LL * (n - 1) * (g - 1);
    i64 ans;
    if (k <= D) {
        ans = k + (k - 1) / (g - 1);
    } else {
        ans = M + (k - D);
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
