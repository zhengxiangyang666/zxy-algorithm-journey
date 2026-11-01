#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
i64 gcd(i64 x, i64 y) {
    return y == 0 ? x : gcd(y, x % y);
}
i64 lcm(i64 x, i64 y) {
    return x / gcd(x, y)*y ;
}
void solve() {
    int n;
    cin >> n;
    vector<i64>a(n), b(n), c(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) {
        cin >> b[i];
        c[i] = b[i] * a[i];
    }
    i64 ans = 1, cur1 = b[0], cur2 = c[0];
    for (int i = 1; i < n; i++) {
        cur1 = lcm(cur1, b[i]);
        cur2 = gcd(cur2, c[i]);
        if (cur2 % cur1 != 0) {
            ans++;
            cur1 = b[i];
            cur2 = c[i];
        }
    }
    cout << ans << endl;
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
