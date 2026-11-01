#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 3050;
const i64 MOD = 1e9 + 7;
i64 fac[MAXN];
i64 mul[MAXN];
i64 f[MAXN][MAXN];
i64 qpow(i64 x, i64 y) {
    i64 res = 1;
    while (y) {
        if (y & 1) res = res * x % MOD;
        x = x * x % MOD;
        y >>= 1;
    }
    return res;
}
void solve() {
    int n;
    i64 x;
    cin >> n >> x;
    i64 add = 0;
    int m = 0;
    i64 p = 1;
    for (int i = 1; i <= n; ++i) {
        char op;
        cin >> op;
        i64 val;
        cin >> val;
        if (op == '+') {
            add = (add + val) % MOD;
        } else if (op == '-') {
            add = (add - val + MOD) % MOD;
        } else if (op == 'x') {
            mul[++m] = val;
            p = p * val % MOD;
        } else if (op == '/') {
            i64 inv = qpow(val, MOD - 2);
            mul[++m] = inv;
            p = p * inv % MOD;
        }
    }

    for (int i = 0; i <= m; ++i) f[i][0] = 1;
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= m; ++j) {
            f[i][j] = (f[i - 1][j] + f[i - 1][j - 1] * mul[i]) % MOD;
        }
    }

    i64 ans = 0;
    i64 inv_fac = qpow(fac[m + 1], MOD - 2);
    for (int i = 0; i <= m; ++i) {
        i64 term = add * f[m][i] % MOD;
        term = term * fac[i] % MOD;
        term = term * fac[m - i] % MOD;
        term = term * inv_fac % MOD;
        ans = (ans + term) % MOD;
    }

    cout << (x * p + ans) % MOD << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    fac[0] = 1;
    for (int i = 1; i < MAXN; ++i) {
        fac[i] = fac[i - 1] * i % MOD;
    }

    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
