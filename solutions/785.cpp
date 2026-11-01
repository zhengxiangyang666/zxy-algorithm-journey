#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 5005;

int n, m;               // m 为合并后的组数
i64 val[MAXN];          // 原始值
i64 need[MAXN];         // 每个组的数量
i64 dp[MAXN][MAXN];     // 记忆化数组

i64 dfs(int x, int left) {
    if (x > m) return 0;
    if (dp[x][left] != -1) return dp[x][left];

    i64 ans = dfs(x + 1, left + 1) + 1;   // 不匹配当前组
    if (left >= need[x])                  // 匹配当前组
        ans = min(ans, dfs(x + 1, left - need[x]));

    return dp[x][left] = ans;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> val[i];

    sort(val + 1, val + n + 1);
    val[0] = 0;   // 便于比较

    m = 0;
    for (int i = 1; i <= n; ++i) {
        if (val[i] > val[i - 1]) need[++m] = 1;
        else need[m]++;
    }

    // 初始化 dp
    for (int i = 1; i <= m; ++i)
        for (int j = 0; j <= n; ++j)
            dp[i][j] = -1;

    cout << dfs(1, 0) << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}
