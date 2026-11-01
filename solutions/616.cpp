#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 998244353;
const int MAXN = 10000005;

vector<char> isPrime(MAXN, 1);
vector<int> primeCnt(MAXN, 1);
vector<int> primes;

int modpow(int a, int e) {
    int res = 1;
    while (e) {
        if (e & 1) res = 1LL * res * a % MOD;
        a = 1LL * a * a % MOD;
        e >>= 1;
    }
    return res;
}

void sieve() {
    for (int i = 2; i < MAXN; ++i) {
        if (isPrime[i]) {
            primeCnt[i] = 1;
            primes.push_back(i);
        }
        for (int p : primes) {
            if (1LL * i * p >= MAXN) break;
            isPrime[i * p] = 0;
            primeCnt[i * p] = primeCnt[i] + 1;
            if (i % p == 0) break;
        }
    }
}

void solve() {
    int n, c;
    cin >> n >> c;
    int ans = c;
    int now = 1LL * c * c % MOD;
    for (int i = 2; i <= n; ++i) {
        if (primeCnt[i] != 1) {
            ans = (ans + 1LL * primes[primeCnt[i] - 2] * now) % MOD;
        } else {
            ans = (ans + now) % MOD;
        }
        now = 1LL * now * c % MOD;
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    sieve();
    int T = 1;
    while (T--) solve();
    return 0;
}
