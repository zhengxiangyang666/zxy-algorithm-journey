#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 10, mod = 998244353;
using i64 = long long;          

struct Node {
    int l, r;
    i64 pro;                    // 线段存在的概率 (模意义下)
    bool operator<(const Node &x) const {
        return l < x.l;
    }
} a[N];

int n, m;
i64 dp[N], P[N];                // P[l] 表示左端点为 l 的所有线段都不存在的概率

i64 qp(i64 a, int b) {         
    i64 res = 1;
    while (b) {
        if (b & 1) res = res * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return res;
}

int main() {
    ios::sync_with_stdio(0), cin.tie(0);
    cin >> n >> m;
    for (int i = 0; i <= m; ++i) P[i] = 1;
    for (int i = 1; i <= n; ++i) {
        int l, r, p, q;
        cin >> l >> r >> p >> q;
        i64 prob = (i64)p * qp(q, mod - 2) % mod;   // 存在的概率 p/q
        a[i].l = l, a[i].r = r, a[i].pro = prob;
        // 左端点为 l 的所有线段都不存在的概率乘上 (1 - prob)
        P[l] = P[l] * ((1 - prob + mod) % mod) % mod;
    }
    // 前缀积：pre[i] = 所有左端点 <= i 的线段都不存在的概率
    for (int i = 1; i <= m; ++i) P[i] = P[i - 1] * P[i] % mod;
    sort(a + 1, a + n + 1);
    dp[0] = 1;
    for (int i = 1; i <= n; ++i) {
        int l = a[i].l, r = a[i].r;
        i64 prob = a[i].pro;
        // tmp = dp[l-1] * (P[r] / P[l-1]) * prob / (1 - prob)
        i64 tmp = dp[l - 1] * P[r] % mod
                * qp(P[l - 1], mod - 2) % mod
                * prob % mod
                * qp((1 - prob + mod) % mod, mod - 2) % mod;
        dp[r] = (dp[r] + tmp) % mod;
    }
    cout << dp[m] << '\n';   
    return 0;
}
