#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MOD = 998244353;
int qpow(int a, i64 e) {
    int r = 1;
    while (e) {
        if (e & 1) r = (i64)r * a % MOD;
        a = (i64)a * a % MOD;
        e >>= 1;
    }
    return r;
}
int inv(int a) { return qpow(a, MOD - 2); }
int P, Q; 
int dfs(int x, int y) {
    if (x == 0) return 0;
    if (y == 0) return 1;
    if (x >= y) {
        int k = x / y;
        int r = x % y;
        int qk = qpow(Q, k);
        if (r == 0) return (1 - qk + MOD) % MOD;
        return ((1 - qk + MOD) + (i64)qk * dfs(r, y)) % MOD;
    }
    int k = y / x;
    int r = y % x;
    int pk = qpow(P, k);
    if (r == 0) return pk;
    return (i64)pk * dfs(x, r) % MOD;
}
void solve() {
    int x, y, a0, a1, b;
    cin >> x >> y >> a0 >> a1 >> b;
    int s = (a0 + a1) % MOD;
    P = (i64)a0 * inv(s) % MOD;
    Q = (i64)a1 * inv(s) % MOD;
    cout << dfs(x, y) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}

