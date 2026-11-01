#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    i64 m, r, c;
    cin >> m >> r >> c;

    double ans = 0.0;
    for (i64 q = 0; q <= 1000; ++q) {
        double shots = (q + 1) * m;
        double time = m + q * (m + r);
        double period = max((double)c, time);
        ans = max(ans, shots / period);
    }
    cout << fixed << setprecision(12) << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
