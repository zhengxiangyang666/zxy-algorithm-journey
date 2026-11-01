#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    i64 x, y;
    cin >> x >> y;

    i64 n = (sqrtl(1 + 8.0L * (x + y)) - 1) / 2;
    while ((n + 1) * (n + 2) / 2 <= x + y) ++n;
    while (n * (n + 1) / 2 > x + y) --n;

    i64 sum = n * (n + 1) / 2;
    i64 pbest = (x - y + sum) / 2;

    i64 L = max(0LL, sum - y);
    i64 R = min(sum, x);

    i64 p = pbest, q = sum - p;
    i64 dist = (i64)4e18;

    for (i64 i = max(L, pbest - 1); i <= min(R, pbest + 1); ++i) {
        i64 cur = (x - i) * (x - i) + (y - (sum - i)) * (y - (sum - i));
        if (cur < dist) {
            dist = cur;
            p = i;
            q = sum - p;
        }
    }

    string s(n, '0');
    i64 cur_p = p;
    for (i64 i = n; i >= 1; --i) {
        if (cur_p >= i) {
            cur_p -= i;
            s[n - i] = 'X';
        }
    }
    for (i64 i = 0; i < n; ++i) {
        if (s[i] == '0') s[i] = 'Y';
    }

    cout << s << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
