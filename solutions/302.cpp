#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1e7 + 5;
vector<int> primes;
bool is_prime[MAXN];

void sieve() {
    fill(is_prime, is_prime + MAXN, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i < MAXN; ++i) {
        if (is_prime[i]) {
            primes.push_back(i);
            if ((long long)i * i < MAXN) {
                for (int j = i * i; j < MAXN; j += i) {
                    is_prime[j] = false;
                }
            }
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
        long long ans = 0; 
        for (int p : primes) {
            if (p > n) break;
            ans += n / p;
        }
        cout << ans << '\n';
    }
    return 0;
}
