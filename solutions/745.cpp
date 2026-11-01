#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 998244353;

void solve() {
    i64 n, k;
    cin >> n >> k;

    vector<i64> func(k + 1), f(k + 1), dp(n - k + 1);

    func[1] = f[1] = 1;
    for (int i = 2; i <= k; ++i) {
        func[i] = func[i - 1] * i % MOD;
        f[i] = func[i];
        for (int j = 1; j < i; ++j) {
            f[i] = (f[i] - f[j] * func[i - j] + MOD) % MOD;
        }
    }

    dp[0] = 1;
    for (i64 i = 1; i <= n - k; ++i) {
        for (i64 j = 1; j <= min(i, k); ++j) {
            dp[i] = (dp[i] + dp[i - j] * f[j]) % MOD;
        }
    }

    cout << dp[n - k] * func[k] % MOD << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
