#include<bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 998244353;
const int MAXN = 300000 + 5;

i64 fac[MAXN], invfac[MAXN];

i64 modpow(i64 a, i64 b) {
    i64 res = 1;
    while (b) {
        if (b & 1) res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}

void init() {
    fac[0] = 1;
    for (int i = 1; i < MAXN; ++i) fac[i] = fac[i-1] * i % MOD;
    invfac[MAXN-1] = modpow(fac[MAXN-1], MOD - 2);
    for (int i = MAXN - 2; i >= 0; --i) invfac[i] = invfac[i+1] * (i+1) % MOD;
}

i64 comb(int n, int k) {
    if (k < 0 || k > n) return 0;
    return fac[n] * invfac[k] % MOD * invfac[n-k] % MOD;
}

void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    i64 sum = 1;
    for (int i = 1; i <= n; i += 3) {
        sort(a.begin() + i, a.begin() + i + 3, greater<int>());
        if (a[i] == a[i+1] && a[i+1] == a[i+2]) sum = sum * 3 % MOD;
        else if (a[i+1] == a[i+2]) sum = sum * 2 % MOD;
    }
    cout << sum * comb(n / 3, n / 6) % MOD << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    init();
    solve();
    return 0;
}
