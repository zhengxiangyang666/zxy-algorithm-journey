#include <bits/stdc++.h>
using namespace std;
using ll = long long;

constexpr ll MAXN = 2e5 + 5;

vector<ll> get_primes(ll x) {
    vector<ll> primes;
    for (ll j = 2; j * j <= x; ++j) {
        if (x % j == 0) {
            primes.push_back(j);
            while (x % j == 0) x /= j;
        }
    }
    if (x > 1) primes.push_back(x);
    return primes;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll t;
    cin >> t;
    while (t--) {
        ll n;
        cin >> n;
        vector<ll> a(n), b(n);
        for (ll i = 0; i < n; ++i) cin >> a[i];
        for (ll i = 0; i < n; ++i) cin >> b[i];  

        vector<bool> vis(MAXN, false);
        bool conflict = false;

        // 第一遍：检查是否有两个数共享质因数
        for (ll x : a) {
            vector<ll> primes = get_primes(x);
            for (ll p : primes) {
                if (vis[p]) {
                    conflict = true;
                    break;
                }
            }
            if (conflict) break;
            for (ll p : primes) vis[p] = true;
        }

        if (conflict) {
            cout << "0\n";
            continue;
        }

        // 第二遍：检查是否存在某个 a[i]+1 与已标记的质因数冲突
        for (ll x : a) {
            ll v = x + 1;
            vector<ll> primes = get_primes(v);
            for (ll p : primes) {
                if (vis[p]) {
                    conflict = true;
                    break;
                }
            }
            if (conflict) break;
        }

        if (conflict) {
            cout << "1\n";
        } else {
            cout << "2\n";
        }
    }
    return 0;
}
