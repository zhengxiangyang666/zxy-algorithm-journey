#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1e5 + 5;
const int MAXM = 2e5 + 5;
const int MOD = 1e9 + 7;

int n, k;
int a[MAXN], val[5];
int sum[MAXN];
int dp[MAXN][1 << 5];
int head[MAXN], to[MAXM], nxt[MAXM], tot;

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs(int u, int f) {
    sum[u] = a[u];
    dp[u][0] = 1;

    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i];
        if (v == f) continue;
        dfs(v, u);

        int tmp[1 << 5];
        for (int j = 0; j < (1 << k); j++) {
            tmp[j] = dp[u][j];
            dp[u][j] = 0;
        }

        sum[u] ^= sum[v];

        // 不切边和切边合并在同一个循环里
        for (int mask = 0; mask < (1 << k); mask++) {
            if (tmp[mask] == 0) continue;
            for (int nmask = 0; nmask < (1 << k); nmask++) {
                if (dp[v][nmask] == 0) continue;

                // 情况1：不切边
                dp[u][mask ^ nmask] = 
                    (dp[u][mask ^ nmask] + tmp[mask] * dp[v][nmask]) % MOD;

                // 情况2：切边，先计算 v 那一块的异或和
                int res = sum[v];
                for (int j = 0; j < k; j++)
                    if (nmask >> j & 1) res ^= val[j];

                for (int j = 0; j < k; j++) {
                    if (res == val[j]) {
                        dp[u][mask ^ nmask ^ (1 << j)] = 
                            (dp[u][mask ^ nmask ^ (1 << j)] + tmp[mask] * dp[v][nmask]) % MOD;
                        break;
                    }
                }
            }
        }
    }
}

void solve() {
    cin >> n >> k;

    tot = 0;
    for (int i = 1; i <= n; i++) head[i] = 0;

    for (int i = 1; i <= n; i++)
        for (int j = 0; j < (1 << k); j++)
            dp[i][j] = 0;

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 0; i < k; i++) cin >> val[i];

    dfs(1, 0);

    i64 ans = 0;
    for (int mask = 0; mask < (1 << k); mask++) {
        if (dp[1][mask] == 0) continue;
        int res = sum[1];
        for (int j = 0; j < k; j++)
            if (mask >> j & 1) res ^= val[j];
        for (int j = 0; j < k; j++) {
            if (res == val[j]) {
                ans = (ans + dp[1][mask]) % MOD;
                break;
            }
        }
    }
    cout << ans << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
