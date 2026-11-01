#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 22;
const int MOD = 998244353;

int n;
int pre[MAXN];
i64 dp[1 << MAXN];

i64 dfs(int mask) {
    if (mask == (1 << n) - 1) return 1;
    if (dp[mask] != -1) return dp[mask];
    i64 res = 0;
    for (int v = 0; v < n; ++v) {
        if (mask & (1 << v)) continue;
        if ((pre[v] & mask) == pre[v]) {
            res += dfs(mask | (1 << v));
            res%=MOD;
        }
    }
    return dp[mask] = res;
}

void solve() {
    cin >> n;
    vector<int> p(n);
    for (int i = 0; i < n; ++i) {
        cin >> p[i];
        --p[i];
    }

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (p[i] > p[j]) {
                pre[j] |= (1 << i);
            }
        }
    }

    memset(dp, -1, sizeof(dp));
    i64 topo_cnt = dfs(0);

    bool has_edge = false;
    for (int i = 0; i < n; ++i) {
        if (pre[i] != 0) {
            has_edge = true;
            break;
        }
    }

    i64 ans = topo_cnt;
    if (has_edge) ans = ans * 2 % MOD;
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
