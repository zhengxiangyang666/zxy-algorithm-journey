#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005, MAXM = 305;
const i64 MOD = 998244353;
i64 g[MAXM][MAXM];
set<int> s;
i64 fac[MAXM], inv_fac[MAXM];
i64 qpow(i64 a, i64 b) {
    i64 r = 1;
    while (b) {
        if (b & 1) r = r * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return r;
}
i64 C(int n, int m) {
    if (m < 0 || m > n) return 0;
    return fac[n] * inv_fac[m] % MOD * inv_fac[n - m] % MOD;
}
int main() {
    int n;
    cin >> n;
    vector<int> a(n + 1);
    fac[0] = 1;
    for (int i = 1; i <= 300; ++i) fac[i] = fac[i - 1] * i % MOD;
    inv_fac[300] = qpow(fac[300], MOD - 2);
    for (int i = 300; i >= 1; --i) inv_fac[i - 1] = inv_fac[i] * i % MOD;

    for (int num = 0; num <= 300; ++num) {
        for (int d = 0; d <= 300; ++d) {
            i64 sum = 0;
            for (int q = 0; q <= num; ++q) {
                i64 term = C(num, q) * qpow(n - q, d) % MOD;
                if (q & 1) sum = (sum - term + MOD) % MOD;
                else       sum = (sum + term) % MOD;
            }
            g[num][d] = sum;
        }
    }

    for (int i = 0; i <= n; ++i) s.insert(i);
    s.insert(n + 1);

    int d = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        if (a[i] == -1) ++d;
        else s.erase(a[i]);

        if (d == 0) {
            cout << *s.begin() << ' ';
            continue;
        }

        i64 ans = 0;
        int cnt = 0;
        auto it = s.begin();
        while (it != s.end() && cnt <= d) {
            ans = (ans + g[cnt][d] * (*it)) % MOD;
            ++cnt;
            ++it;
        }
        cout << ans << ' ';
    }
    cout << '\n';
    return 0;
}
