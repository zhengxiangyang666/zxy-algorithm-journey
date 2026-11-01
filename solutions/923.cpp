#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 500005;
const i64 MOD = 1e9 + 7;

int n;
i64 a[MAXN], ps[MAXN];
i64 fac[MAXN], invfac[MAXN];

i64 qpow(i64 a, i64 b) {
    i64 res = 1;
    while (b) {
        if (b & 1) res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}

void pre() {
    fac[0] = 1;
    for (int i = 1; i < MAXN; ++i) {
        fac[i] = fac[i - 1] * i % MOD;
    }
    invfac[MAXN - 1] = qpow(fac[MAXN - 1], MOD - 2);
    for (int i = MAXN - 2; i >= 0; --i) {
        invfac[i] = invfac[i + 1] * (i + 1) % MOD;
    }
}

i64 C(int n, int k) {
    if (k < 0 || k > n || n >= MAXN) return 0;
    return fac[n] * invfac[k] % MOD * invfac[n - k] % MOD;
}

i64 sol(int l, int r) {
    if (l > r) return 1;
    i64 len = r - l + 1;
    if (ps[r] - ps[l - 1] != len * (len + 1) / 2) return 0;

    int k = -1;
    for (int i = 0; i <= (r - l) / 2; ++i) {
        int x = l + i;
        if (a[x] == (i64)(x - l + 1) * (r - x + 1)) {
            k = x;
            break;
        }
        int y = r - i;
        if (x != y && a[y] == (i64)(y - l + 1) * (r - y + 1)) {
            k = y;
            break;
        }
    }

    if (k == -1) return 0;

    i64 L = sol(l, k - 1);
    if (!L) return 0;
    i64 R = sol(k + 1, r);
    if (!R) return 0;

    return L * R % MOD * C(r - l, k - l) % MOD;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        ps[i] = ps[i - 1] + a[i];
    }

    if (ps[n] != (i64)n * (n + 1) / 2) {
        cout << 0 << endl;
    } else {
        cout << sol(1, n) << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    pre();

    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
