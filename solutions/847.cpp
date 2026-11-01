#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const i64 MOD = 998244353;

i64 modpow(i64 a, i64 b) {
    i64 res = 1 % MOD;
    a %= MOD;
    while (b) {
        if (b & 1) res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}

void solve() {
    i64 n, m;
    cin >> n >> m;

    i64 N = modpow(2, m);
    i64 b = (N - 1 + MOD) % MOD;

    i64 ans = modpow(b, n - 1);

    if (n % 2 == 0) {
        i64 extra = modpow(b, n / 2);
        if ((n / 2) % 2 == 1) {
            ans = (ans - extra + MOD) % MOD;
        } else {
            ans = (ans + extra) % MOD;
        }
    }

    cout << ans << endl;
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
