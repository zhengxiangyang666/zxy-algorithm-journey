#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MOD = 998244353;

// 快速幂：计算 x^b % MOD
i64 qpow(int x, int b) {
    i64 res = 1;
    while (b) {
        if (b & 1) res = res * x % MOD;
        x = 1LL * x * x % MOD;
        b >>= 1;
    }
    return res;
}

int main() {
    int n;
    cin >> n;
    vector<int> a(n + 1), sum(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    // 预处理：sum[i] = max{ a[j] | j 是 i 的倍数 }
    for (int i = 1; i <= n; ++i) {
        for (int j = i; j <= n; j += i) {
            sum[i] = max(sum[i], a[j]);
        }
    }

    sort(sum.begin() + 1, sum.end(), greater<int>());
    i64 ans = 0;
    for (int i = 1; i <= n; ++i) {
        ans = (ans + qpow(2, n - i) * sum[i]) % MOD;
    }
    cout << ans << endl;
    return 0;
}
