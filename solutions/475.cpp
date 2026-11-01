
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
i64 p[15];
void solve() {
    int A, B, C;
    i64 k;
    cin >> A >> B >> C >> k;
    i64 cnt = 0;
    for (i64 a = p[A - 1]; a < p[A]; ++a) {
        i64 l = max(p[B - 1], p[C - 1] - a);
        i64 r = min(p[B] - 1, p[C] - 1 - a);
        if (l > r) continue;
        i64 len = r - l + 1;
        if (cnt + len >= k) {
            i64 b = l + (k - cnt - 1);
            i64 c = a + b;
            cout << a << " + " << b << " = " << c << '\n';
            return;
        }
        cnt += len;
    }
    cout << -1 << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    p[0] = 1;
    for (int i = 1; i <= 10; ++i) p[i] = p[i - 1] * 10;
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
