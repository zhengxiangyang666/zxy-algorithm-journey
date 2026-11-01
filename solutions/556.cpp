#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXV = 10000000;          // 值域上限 1e7
vector<int> primes;
int min_factor[MAXV + 1];           // 记录最小质因子

void sieve() {
    for (int i = 2; i <= MAXV; ++i) {
        if (min_factor[i] == 0) {   // i 是质数
            min_factor[i] = i;
            primes.push_back(i);
        }
        for (int p : primes) {
            if (p > min_factor[i] || (i64)i * p > MAXV) break;
            min_factor[i * p] = p;
        }
    }
}

void solve() {
    i64 x, y;
    cin >> x >> y;
    if (x == y) {
        cout << (x == 1 ? 1 : 0) << '\n';
        return;
    }
    i64 d = abs(x - y);
    if (d == 1) {
        cout << "-1\n";
        return;
    }

    i64 ans = LLONG_MAX;
    i64 tmp = d;
    while (tmp > 1) {
        i64 p = min_factor[tmp];    // 直接取最小质因子，无需试除
        ans = min(ans, (p - x % p) % p);
        while (tmp % p == 0) tmp /= p;
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    sieve();
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
