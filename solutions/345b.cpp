#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 100005;
vector<bool> is_prime;
vector<int> primes;
void sieve(int n) {
    is_prime.assign(n + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i <= n; ++i) {
        if (is_prime[i]) primes.push_back(i);
        for (int j = 0; j < (int)primes.size() && i * primes[j] <= n; ++j) {
            is_prime[i * primes[j]] = false;
            if (i % primes[j] == 0) break;
        }
    }
}
void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1), vis(n + 1, 0);
    for (int i = 1; i <= n; ++i) a[i] = i;

    for (int i = n; i > n / 2; --i) {
        if (is_prime[i]) vis[i] = 1;
    }

    for (int i = n / 2; i >= 2; --i) {
        if (!is_prime[i] || vis[i]) continue;
        vector<int> temp;
        for (int j = 1; i * j <= n; ++j) {
            if (!vis[i * j]) temp.push_back(a[i * j]);
        }
        if (temp.empty()) continue;
        int cnt = 1;
        for (int j = 1; i * j <= n; ++j) {
            if (!vis[i * j]) {
                a[i * j] = temp[(cnt++) % temp.size()];
                vis[i * j] = 1;
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        cout << a[i] << (i == n ? '\n' : ' ');
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    sieve(MAXN - 1);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}
