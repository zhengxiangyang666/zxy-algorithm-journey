#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int n;
i64 l[200005], r[200005];

i64 f(i64 x) {
    i64 s = 0;
    for (int i = 0; i < n; ++i) {
        if (x < l[i]) s += (l[i] - x) * (l[i] - x);
        else if (x > r[i]) s += (x - r[i]) * (x - r[i]);
    }
    return s;
}

void solve() {
    cin >> n;
    i64 lo = 1e18, hi = -1e18;
    for (int i = 0; i < n; ++i) {
        cin >> l[i] >> r[i];
        lo = min(lo, l[i]);
        hi = max(hi, r[i]);
    }
    while (hi - lo > 2) {
        i64 m1 = lo + (hi - lo) / 3;
        i64 m2 = hi - (hi - lo) / 3;
        if (f(m1) < f(m2)) hi = m2;
        else lo = m1;
    }
    i64 ans = f(lo);
    for (i64 x = lo + 1; x <= hi; ++x) ans = min(ans, f(x));
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
