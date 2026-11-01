#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MOD = 998244353;
i64 pw(i64 a, i64 b) {
    i64 r = 1; a %= MOD;
    while (b) { if (b & 1) r = r * a % MOD; a = a * a % MOD; b >>= 1; }
    return r;
}
i64 inv(i64 a) { return pw(a, MOD - 2); }
int n, K;
void solve() {
    cin >> n >> K;
    vector<i64> a(n + 1), pa(n + 1), pb(n + 1);
    for (int v = 1; v <= n; ++v) {
        a[v] = inv(n - v + 1);
        pa[v] = 1;
        pb[v] = 1;
    }
    i64 ans = 0, C = 1;
    for (int j = 1; j <= K; ++j) {
        C = C * (K - j + 1) % MOD * inv(j) % MOD;
        i64 q = 1;
        for (int v = 1; v <= n - 1; ++v) {
            pa[v] = pa[v] * a[v] % MOD;
            pb[v] = pb[v] * ((1 - a[v] + MOD) % MOD) % MOD;
            q = q * ((pa[v] + pb[v]) % MOD) % MOD;
        }
        i64 t = C * q % MOD;
        if (j & 1) ans = (ans + t) % MOD;
        else ans = (ans - t + MOD) % MOD;
    }
    cout << ans << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
