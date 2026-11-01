#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MOD = 998244353;

i64 fac[MAXN];

i64 modpow(i64 a, i64 e) {
    i64 r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

i64 inv(i64 x) {
    return modpow(x, MOD - 2);
}

i64 C(int n, int k) {
    if (k < 0 || k > n) return 0;
    return fac[n] * inv(fac[k]) % MOD * inv(fac[n - k]) % MOD;
}

void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    i64 ans = 1;
    int c = 0;
    bool ok = true;

    for (int i = n; i >= 1; --i) {
        if (2 * i <= n) c += 2;
        else if (2 * i == n + 1) c += 1;

        if (c < a[i]) {
            ok = false;
            break;
        }

        ans = ans * C(c, a[i]) % MOD;
        c -= a[i];
    }

    if (!ok || c != 0) {
        cout << 0 << '\n';
    } else {
        cout << ans << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    fac[0] = 1;
    for (int i = 1; i < MAXN; ++i) fac[i] = fac[i - 1] * i % MOD;

    int T;
    cin >> T;
    while (T--) {
        solve();
    }

    return 0;
}
