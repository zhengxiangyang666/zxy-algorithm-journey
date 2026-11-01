#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 1000000007;
i64 n;
i64 dp[62][2][2][2];

i64 dfs(int pos, int limit, int pre, int started) {
    if (pos < 0) return pre == 0 && started;
    i64 &res = dp[pos][limit][pre][started];
    if (res != -1) return res;
    res = 0;
    int cur = (n >> pos) & 1;

    if (limit) {
        for (int k1 = 0; k1 <= 1; k1++) {
            for (int k2 = 0; k2 <= cur; k2++) {
                if ((k1 & k2) != pre) continue;
                if (!started && k1 == 1) continue;
                res += dfs(pos - 1, k2 ==    cur, k1 ^ k2, started || (k2 == 1));
            }
        }
    } else {
        for (int k1 = 0; k1 <= 1; k1++) {
            for (int k2 = 0; k2 <= 1; k2++) {
                if ((k1 & k2) != pre) continue;
                if (!started && k1 == 1) continue;
                res += dfs(pos - 1, 0, k1 ^ k2, started || (k2 == 1));
            }
        }
    }
    return res %= MOD;
}

void solve() {
    cin >> n;
    memset(dp, -1, sizeof(dp));
    cout << dfs(60, 1, 0, 0) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
