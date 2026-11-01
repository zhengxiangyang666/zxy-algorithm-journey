#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 998244353;
const int MAXN = 300000;
const i64 INV2 = (MOD + 1) / 2;

i64 pow2[MAXN + 1], pow3[MAXN + 1];

i64 modpow(i64 a, i64 b) {
    i64 r = 1;
    while (b) {
        if (b & 1) r = r * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return r;
}

void init() {
    pow2[0] = pow3[0] = 1;
    for (int i = 1; i <= MAXN; ++i) {
        pow2[i] = pow2[i - 1] * 2 % MOD;
        pow3[i] = pow3[i - 1] * 3 % MOD;
    }
}

void solve() {
    int n;
    cin >> n;
    vector<i64> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    sort(a.begin(), a.end());

    i64 ans = 0;
    for (int i = 0; i < n; ++i) {
        i64 term = a[i] % MOD;
        term = term * pow2[n - i - 1] % MOD;
        term = term * ((pow3[i] + 1) % MOD) % MOD;
        term = term * INV2 % MOD;
        ans = (ans + term) % MOD;
    }

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    init();

    solve();
    return 0;
}
