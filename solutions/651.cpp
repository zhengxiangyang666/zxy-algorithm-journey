#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200002;
const int MOD = 998244353;
int qpow(int a, int b = MOD - 2) {
    int ret = 1;
    while (b) {
        if (b & 1) ret =ret * a % MOD;
        a = (i64)a * a % MOD;
        b >>= 1;
    }
    return ret;
}
void solve() {
    int n, q;
    cin >> n >> q;
    vector<int> a(n + 1), b(n + 1), c(n + 1), d(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        c[i] = a[i];
    }
    for (int i = 1; i <= n; ++i) {
        cin >> b[i];
        d[i] = b[i];
    }
    sort(c.begin() + 1, c.end());
    sort(d.begin() + 1, d.end());
    int ans = 1;
    for (int i = 1; i <= n; ++i) {
        ans =ans * min(c[i], d[i]) % MOD;
    }
    cout << ans << ' ';
    while (q--) {
        int op, x;
        cin >> op >> x;
        int p = 0;

        if (op == 1) {
            p = upper_bound(c.begin() + 1, c.end(), a[x]) - c.begin() - 1;
            ans = ans * qpow(min(c[p], d[p])) % MOD;
            ++a[x];
            ++c[p];
        }
        else {
            p = upper_bound(d.begin() + 1, d.end(), b[x]) - d.begin() - 1;
            ans = ans * qpow(min(c[p], d[p])) % MOD;
            ++b[x];
            ++d[p];
        }

        ans = ans * min(c[p], d[p]) % MOD;
        cout << ans << ' ';
    }
    cout << '\n';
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
