#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
i64 gcd(i64 a, i64 b) {
    return b ? gcd(b, a % b) : a;
}
void solve() {
    int T;
    cin >> T;
    int mid = (int)sqrt(2.0 * T);
    int c = 1;
    double best = 1e100;
    for (int d = -1; d <= 1; ++d) {
        int x = mid + d;
        if (x < 1) x = 1;
        if (x > T) x = T;
        double v = 1.0 * (x - 1) / 2 + 1.0 * T / x;
        if (v < best) {
            best = v;
            c = x;
        }
    }
    i64 up = 1LL * c * c - c + 2LL * T;
    i64 down = 2LL * c;
    i64 g = gcd(up, down);
    cout << up / g << ' ' << down / g << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}

