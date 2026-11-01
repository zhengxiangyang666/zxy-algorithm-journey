#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

i64 gcd(i64 a, i64 b) {
    return b ? gcd(b, a % b) : a;
}

void solve() {
    i64 l, r, g;
    cin >> l >> r >> g;
    l = (l + g - 1) / g;
    r = r / g;

    i64 len = r - l;
    while (len >= 0) {
        for (i64 i = l; i <= r - len; ++i) {
            if (gcd(i, i + len) == 1) {
                cout << i * g << ' ' << (i + len) * g << endl;
                return;
            }
        }
        --len;
    }
    cout << -1 << ' ' << -1 << endl;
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
