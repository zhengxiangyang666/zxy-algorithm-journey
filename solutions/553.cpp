#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

vector<int> primes;
void sieve() {
    const int N = 31623;
    vector<bool> is(N + 1, true);
    is[0] = is[1] = false;
    for (int i = 2; i <= N; ++i) {
        if (is[i]) {
            primes.push_back(i);
            for (i64 j = 1LL * i * i; j <= N; j += i)
                is[j] = false;
        }
    }
}
void solve() {
    int n;
    cin >> n;
    unordered_set<int> seen;
    unordered_set<int> unique;
    bool flag = false;
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        if (flag) continue;
        if (x == 1) continue;
        if (unique.count(x)) {
            flag = true;
            continue;
        }
        unique.insert(x);
        int t = x;
        for (int p : primes) {
            if (1LL * p * p > t) break;
            if (t % p == 0) {
                if (seen.count(p)) {
                    flag = true;
                    break;
                }
                seen.insert(p);
                while (t % p == 0) t /= p;
            }
        }
        if (t > 1) {
            if (seen.count(t)) flag = true;
            else seen.insert(t);
        }
    }
    cout << (flag ? "YES" : "NO") << endl;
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
