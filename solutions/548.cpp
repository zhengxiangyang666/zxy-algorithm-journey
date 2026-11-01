#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    i64 n, x;
    cin >> n >> x;
    if ((n & x) != x) {
        cout << -1 << '\n';
        return;
    }
    i64 Min = n, Max = (1LL << 62);
    for (int k = 0; k < 60; ++k) {
        if ((n >> k) & 1) {
            i64 lim = ((n >> k) + 1) << k;
            if ((x >> k) & 1) {
                Max = min(Max, lim - 1);
            } else {
                Min = max(Min, lim);
            }
        }
    }
    if (Min <= Max) cout << Min << '\n';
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
