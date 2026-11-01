#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 998244353;
const int MAXN = 300005;

int n, V;
int a[MAXN];
i64 fac[MAXN], invfac[MAXN];

i64 modpow(i64 a, i64 b) {
    i64 r = 1;
    while (b) {
        if (b & 1) r = r * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return r;
}

void init() {
    fac[0] = 1;
    for (int i = 1; i <= MAXN; ++i) fac[i] = fac[i - 1] * i % MOD;
    invfac[MAXN] = modpow(fac[MAXN], MOD - 2);
    for (int i = MAXN; i >= 1; --i) invfac[i - 1] = invfac[i] * i % MOD;
}

i64 comb(int n, int k) {
    if (k < 0 || k > n) return 0;
    return fac[n] * invfac[k] % MOD * invfac[n - k] % MOD;
}

i64 calc(int x) {
    int v = x;
    i64 ans = 0;
    for (int i = 1; i <= n; ++i) {
        if (2 * a[i] > x) break;
        ans = (ans + comb(n - 1, n - i)) % MOD;
    }
    for (int r = 2, l = n; r <= n; ++r) {
        while (l >= 1 && v - a[r] < a[l]) --l;
        int j = min(r - 1, l);
        if (j >= 1) ans = (ans + comb(n - r + j, j - 1)) % MOD;
    }
    return ans;
}

void solve() {
    cin >> n >> V;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    sort(a + 1, a + n + 1);

    i64 ans = (calc(2 * V) - calc(2 * V - 1) + MOD) % MOD;
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    init();
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 998244353;
const int MAXN = 400005;            // pre 里组合数上指标最大约 2n

int n, V;
int a[MAXN];
int val[MAXN], L[MAXN], R[MAXN], m; // 相等值压成的块：块的值、左端点、右端点
i64 fac[MAXN], invfac[MAXN];

// 快速幂
i64 modpow(i64 a, i64 b) {
    i64 r = 1;
    while (b) {
        if (b & 1) r = r * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return r;
}

// 预处理阶乘和逆阶乘
void init() {
    fac[0] = 1;
    for (int i = 1; i < MAXN; ++i) fac[i] = fac[i - 1] * i % MOD;
    invfac[MAXN - 1] = modpow(fac[MAXN - 1], MOD - 2);
    for (int i = MAXN - 1; i >= 1; --i) invfac[i - 1] = invfac[i] * i % MOD;
}

// 组合数
i64 comb(int n, int k) {
    if (k < 0 || k > n) return 0;
    return fac[n] * invfac[k] % MOD * invfac[n - k] % MOD;
}

// 二维前缀：所有 A<=X 且 B<=Y 的 C(A+B,A) 之和
// 固定 A 对 B 用曲棍球，再对 A 用一次，得 C(X+Y+2, X+1) - 1
i64 pre(int A, int B) {
    if (A < 0 || B < 0) return 0;
    return (comb(A + B + 2, A + 1) - 1 + MOD) % MOD;
}

// 矩形和：用四个前缀容斥出 [a1,a2] x [b1,b2]
i64 rect(int a1, int a2, int b1, int b2) {
    return ((pre(a2, b2) - pre(a1 - 1, b2) - pre(a2, b1 - 1) + pre(a1 - 1, b1 - 1)) % MOD + MOD) % MOD;
}

void solve() {
    cin >> n >> V;
    for (int i = 1; i <= n; ++i) cin >> a[i];

    // 排序，之后中位只由“位置”决定
    sort(a + 1, a + n + 1);

    // 奇数长度：中位位置 i 必须满足 a[i] = V
    // 左右各选同样多个 k，Σ_k C(i-1,k)C(n-i,k) = C(n-1,i-1)
    i64 ans = 0;
    for (int i = 1; i <= n; ++i)
        if (a[i] == V) ans = (ans + comb(n - 1, n - i)) % MOD;

    // 把相等值压成连续块，重复值要按位置分别贡献，不能只乘个数
    m = 0;
    for (int i = 1; i <= n; ++i) {
        int j = i;
        while (j + 1 <= n && a[j + 1] == a[i]) ++j;
        ++m;
        val[m] = a[i];
        L[m] = i;
        R[m] = j;
        i = j;
    }

    // 偶数长度：两个中位位置 p<q 必须满足 a[p]+a[q] = 2V
    // 夹在 p、q 之间的位置全不能选，左右各选同样多个
    // 固定块 k 的值 u，找 v = 2V - u 所在的块 t
    for (int k = 1; k <= m; ++k) {
        i64 v = 2LL * V - val[k];
        int t = lower_bound(val + 1, val + m + 1, v) - val;
        if (t > m || val[t] != v) continue; // v 不存在
        // val[k] > v 时跳过：这一对在较小值那一块已经统计过

        if (val[k] < v) {
            // 异值块：A = p-1 在块 k 的区间，B = n-q 在块 t 的区间
            // 两个下标独立变化，求和区域是矩形
            ans = (ans + rect(L[k] - 1, R[k] - 1, n - R[t], n - L[t])) % MOD;
        } else if (val[k] == V) {
            // 同值块 u = v = V：要求 p < q，A、B 不独立，矩形不适用
            // 固定 p，对 q 的求和令 j = n-q，用曲棍球前缀相减
            for (int p = L[k]; p < R[k]; ++p) {
                int j1 = n - R[k], j2 = n - p - 1;
                ans = (ans + comb(p + j2, p) - comb(p - 1 + j1, p) + MOD) % MOD;
            }
        }
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    init();
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
