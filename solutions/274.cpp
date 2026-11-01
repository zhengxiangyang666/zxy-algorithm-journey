#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;
using i64 = long long;

// 快速幂：计算 base^exp % MOD
i64 fast_pow(i64 base, i64 exp) {
    base %= MOD;
    i64 result = 1;
    while (exp > 0) {
        if (exp & 1) result = result * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return result;
}

// 排列数 P(m, n) = n * (n-1) * ... * (n-m+1)  模 MOD
// 要求 0 <= m <= n
i64 permutation(int m, int n) {
    i64 res = 1;
    for (int i = n - m + 1; i <= n; ++i) {
        res = res * i % MOD;
    }
    return res;
}

// 组合数 C(m, n) = P(m, n) / m!  模 MOD
// 使用费马小定理求逆元
i64 combination(int m, int n) {
    i64 numerator = permutation(m, n);
    i64 denominator = 1;
    for (int i = 1; i <= m; ++i) {
        denominator = denominator * i % MOD;
    }
    // 分母的逆元 = denominator^(MOD-2) % MOD
    return numerator * fast_pow(denominator, MOD - 2) % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<i64> p(n + 1);   // p[0] 特殊，p[1..n] 为输入序列
        for (int i = 0; i <= n; ++i) {
            cin >> p[i];
        }

        // 找出 p[1..n] 中的最大值
        i64 mx = 0;
        for (int i = 1; i <= n; ++i) {
            if (p[i] > mx) mx = p[i];
        }

        i64 ans = 1;
        int a = 0;   // 记录 p[1..n] 中等于 mx 的个数

        // 调整 p[1..n] 中所有小于 mx-1 的值，从 p[0] 中借用差值
        for (int i = 1; i <= n; ++i) {
            if (p[i] < mx - 1) {
                i64 need = (mx - 1) - p[i];
                p[0] -= need;
                p[i] = mx - 1;
                if (p[0] < 0) ans = 0;   // 不够借，方案数为0
            }
            if (p[i] == mx) {
                ++a;
            }
        }

        i64 m = p[0];   // 剩余可分配的额度
        if (m <= n - a) {
            // 组合数部分：从 n-a 个位置中选 m 个，然后排列剩余元素
            ans = ans * combination(m, n - a) % MOD;
            ans = ans * permutation(a + m, a + m) % MOD;
            ans = ans * permutation(n - a - m, n - a - m) % MOD;
        } else {
            // 额度足够，直接全排列
            ans = ans * permutation(n, n) % MOD;
        }

        cout << ans << '\n';
    }
    return 0;
}
