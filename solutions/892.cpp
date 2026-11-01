#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 5005;
const int MOD = 998244353;

int n;
string s;
// 去掉 f23 数组，只保留 lcp, f14, g23
int lcp[MAXN][MAXN], f14[MAXN][MAXN], g23[MAXN][MAXN];
int ans;

void solve() {
    cin >> s;
    n = s.size();
    s = " " + s;

    // 1. 预处理 LCP
    for (int i = n; i >= 1; --i) {
        for (int j = n; j >= i; --j) {
            if (s[i] != s[j]) lcp[i][j] = 0;
            else lcp[i][j] = lcp[i + 1][j + 1] + 1;
        }
    }

    // 2. 计算 f14
    for (int i = 1; i <= n; ++i) {
        for (int j = i + 1; j <= n; ++j) {
            f14[i][j] = (f14[i][j] + 1) % MOD;
            int pos = min(i + lcp[i][j], j);
            f14[pos][j] = (f14[pos][j] + MOD - 1) % MOD;
        }
    }
    for (int i = 1; i <= n; ++i) {
        for (int j = i + 1; j <= n; ++j) {
            f14[i][j] = (f14[i][j] + f14[i - 1][j]) % MOD;
        }
    }

    // 3. 计算 g23 (原地变成 f23)
    for (int i = 1; i <= n; ++i) {
        for (int j = i + 1; j <= n; ++j) {
            g23[i][j] = (g23[i][j] + 1) % MOD;
            int pos = j + min(lcp[i][j], j - i);
            g23[i][pos] = (g23[i][pos] + MOD - 1) % MOD;
        }
    }
    // 先对第二维做前缀和，还原出真正的方案数
    for (int i = 1; i <= n; ++i) {
        for (int j = i + 1; j <= n; ++j) {
            g23[i][j] = (g23[i][j] + g23[i][j - 1]) % MOD;
        }
    }

    // 4. 原地将 g23 变成 f23 (二维后缀和 + 前缀和)
    // 对第一维做后缀和
    for (int i = n; i >= 1; --i) {
        for (int j = i + 1; j <= n; ++j) {
            g23[i][j] = (g23[i][j] + g23[i + 1][j]) % MOD;
        }
    }
    // 对第二维做前缀和
    for (int i = n; i >= 1; --i) {
        for (int j = i + 1; j <= n; ++j) {
            g23[i][j] = (g23[i][j] + g23[i][j - 1]) % MOD;
        }
    }

    // 5. 合并答案，此时 g23 已经就是 f23
    ans = 0;
    for (int i = 1; i <= n; ++i) {
        for (int j = i; j <= n; ++j) {
            ans = (ans + (i64)f14[i][j] * g23[i + 1][j - 1]) % MOD;
        }
    }

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
