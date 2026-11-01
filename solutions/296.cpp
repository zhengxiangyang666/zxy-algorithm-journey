#include <bits/stdc++.h>
using namespace std;

const long long MAXV = 40000000;   // 足够包含前 200000 个素数
vector<int> primes;

void sieve() {
    vector<bool> is_prime(MAXV + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i <= MAXV; ++i) {
        if (is_prime[i]) {
            primes.push_back(i);
            for (int j = i * 2; j <= MAXV; j += i)
                is_prime[j] = false;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    sieve();

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];
        sort(a.begin(), a.end(), greater<int>());

        long long sum_a = 0, sum_p = 0;
        int ans = 0;
        // 确保 i 不超过 primes 的大小（实际 n 一定 <= primes.size()）
        for (int i = 0; i < n; ++i) {
            sum_a += a[i];
            sum_p += primes[i];
            if (sum_a >= sum_p)
                ans = i + 1;
        }
        cout << n - ans << '\n';
    }
    return 0;
}
