#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

i64 gcd(i64 x, i64 y) {
    return y == 0 ? x : gcd(y, x % y);
}

void solve() {
    int n;
    cin >> n;
    vector<i64> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    if (n == 1) {
        cout << "YES" << endl;
        return;
    }

    vector<i64> b(n + 1);
    for (int i = 1; i < n; ++i) {
        b[i] = gcd(a[i], a[i + 1]);
    }
    b[n] = 2e18;

    vector<char> pre(n + 1, 0), suf(n + 2, 0);
    pre[0] = 1;
    for (int i = 1; i < n; ++i) {
        pre[i] = pre[i - 1] && (b[i] >= b[i - 1]);
    }

    suf[n - 1] = 1;
    suf[n] = 1;
    for (int i = n - 2; i >= 1; --i) {
        suf[i] = suf[i + 1] && (b[i] <= b[i + 1]);
    }

    bool ok = pre[n - 2] || suf[2];

    for (int i = 2; i < n; ++i) {
        i64 k = gcd(a[i - 1], a[i + 1]);
        if (pre[i - 2] && suf[i + 1] && k >= b[i - 2] && k <= b[i + 1]) {
            ok = true;
            break;
        }
    }

    cout << (ok ? "YES" : "NO") << endl;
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
