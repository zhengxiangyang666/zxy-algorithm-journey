#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    i64 x;
    cin >> x;
    if (x == 0) {
        cout << 0 << endl;
        return;
    }
    i64 ans = x;
    i64 lim = sqrt(x) + 2;
    for (i64 a = 1; a <= lim; ++a) {
        i64 b = x / a;
        for (i64 b2 = b - 1; b2 <= b + 1; ++b2) {
            if (b2 < 0) continue;
            i64 c = x - a * b2;
            if (c < 0) continue;
            i64 mx = max({a, b2, c});
            i64 mn = min({a, b2, c});
            ans = min(ans, mx - mn);
        }
    }
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
