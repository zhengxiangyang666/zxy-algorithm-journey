#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 13;
const i64 INF = 4e18;

int n;
struct Node {
    int y, z;
    i64 val;
};
vector<Node> nodes[MAXN];
i64 dp[MAXN][1 << MAXN][1 << MAXN];

i64 dfs(int i, int masky, int maskz) {
    if (i == n) return 0;
    if (dp[i][masky][maskz] != -1) return dp[i][masky][maskz];
    i64 ans = INF;
    for (const auto &p : nodes[i]) {
        int y = p.y, z = p.z;
        if (masky & (1 << y)) continue;
        if (maskz & (1 << z)) continue;
        ans = min(ans, p.val + dfs(i + 1, masky | (1 << y), maskz | (1 << z)));
    }
    return dp[i][masky][maskz] = ans;
}

void solve() {
    cin >> n;
    for (int i = 0; i < n; i++) nodes[i].clear();
    for (int x = 0; x < n; x++) {
        for (int y = 0; y < n; y++) {
            for (int z = 0; z < n; z++) {
                i64 val;
                cin >> val;
                nodes[x].push_back({y, z, val});
            }
        }
    }
    for (int i = 0; i <= n; i++) {
        for (int j = 0; j < (1 << n); j++) {
            for (int k = 0; k < (1 << n); k++) {
                dp[i][j][k] = -1;
            }
        }
    }
    i64 ans = dfs(0, 0, 0);
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
