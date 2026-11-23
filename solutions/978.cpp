#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int INF = -1000000;
int dp[10][10][10][10][10][10];
int tv[6] = {1000, 200, 300, 400, 500, 600};

int dfs(int i, int j, int k, int l, int m, int n) {
    if (i < 0 || j < 0 || k < 0 || l < 0 || m < 0 || n < 0) return INF;
    int &d = dp[i][j][k][l][m][n];
    if (d != -1) return d;
    d = 0;
    d = max(d, dfs(i - 1, j, k, l, m, n) + 100);
    d = max(d, dfs(i, j, k, l, m - 1, n) + 50);
    d = max(d, dfs(i - 1, j - 1, k - 1, l - 1, m - 1, n - 1) + 1500);
    d = max(d, dfs(i, j - 1, k - 1, l - 1, m - 1, n - 1) + 750);
    d = max(d, dfs(i - 1, j - 1, k - 1, l - 1, m - 1, n) + 500);
    d = max(d, dfs(i - 3, j, k, l, m, n) + 1000);
    d = max(d, dfs(i, j - 3, k, l, m, n) + 200);
    d = max(d, dfs(i, j, k - 3, l, m, n) + 300);
    d = max(d, dfs(i, j, k, l - 3, m, n) + 400);
    d = max(d, dfs(i, j, k, l, m - 3, n) + 500);
    d = max(d, dfs(i, j, k, l, m, n - 3) + 600);
    return d;
}

void solve() {
    int c[6];
    for (int i = 0; i < 6; i++) cin >> c[i];
    int w0 = *min_element(c, c + 6);
    i64 ans = 0;
    for (int w = max(0, w0 - 2); w <= w0; w++) {
        int b[6];
        for (int i = 0; i < 6; i++) b[i] = c[i] - w;
        int z0 = *min_element(b + 1, b + 6);
        for (int z = max(0, z0 - 2); z <= z0; z++) {
            int r[6];
            for (int i = 0; i < 6; i++) r[i] = b[i] - (i ? z : 0);
            i64 v = 1500LL * w + 750LL * z;
            for (int i = 0; i < 6; i++) {
                int q = max(0, r[i] - 7) / 3;
                v += 1LL * q * tv[i];
                r[i] -= 3 * q;
            }
            ans = max(ans, v + dfs(r[0], r[1], r[2], r[3], r[4], r[5]));
        }
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    memset(dp, -1, sizeof dp);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
