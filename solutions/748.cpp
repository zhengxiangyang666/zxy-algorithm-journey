#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXV = 1000000;
const int MOD = 998244353;

int pre[MAXV + 5];
int dp[200005];

vector<int> getPrimes(int x) {
    vector<int> res;
    for (int p = 2; p * p <= x; ++p) {
        if (x % p == 0) {
            res.push_back(p);
            while (x % p == 0) x /= p;
        }
    }
    if (x > 1) res.push_back(x);
    return res;
}

void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    for (int i = 1; i <= MAXV; ++i) pre[i] = 0;
    for (int i = 1; i <= n; ++i) dp[i] = 0;

    dp[1] = 1;
    vector<int> p1 = getPrimes(a[1]);
    int k = p1.size();
    for (int mask = 1; mask < (1 << k); ++mask) {
        int prod = 1;
        for (int j = 0; j < k; ++j)
            if (mask & (1 << j)) prod *= p1[j];
        pre[prod] = (pre[prod] + dp[1]) % MOD;
    }

    for (int i = 2; i <= n; ++i) {
        vector<int> primes = getPrimes(a[i]);
        k = primes.size();
        i64 val = 0;

        for (int mask = 1; mask < (1 << k); ++mask) {
            int prod = 1, cnt = 0;
            for (int j = 0; j < k; ++j) {
                if (mask & (1 << j)) {
                    prod *= primes[j];
                    ++cnt;
                }
            }
            if (cnt & 1) val += pre[prod];
            else         val -= pre[prod];
            val %= MOD;
        }
        if (val < 0) val += MOD;
        dp[i] = (int)val;

        for (int mask = 1; mask < (1 << k); ++mask) {
            int prod = 1;
            for (int j = 0; j < k; ++j)
                if (mask & (1 << j)) prod *= primes[j];
            pre[prod] = (pre[prod] + dp[i]) % MOD;
        }
    }

    cout << dp[n] << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
