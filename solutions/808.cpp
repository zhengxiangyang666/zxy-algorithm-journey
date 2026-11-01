#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 1e3+5;
const i64 NEG = -4e18;
int n, m;
int a[MAXN][MAXN];
int f[MAXN][MAXN], g[MAXN][MAXN];
i64 best1[2*MAXN], best2[2*MAXN];
int id1[2*MAXN];

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            cin >> a[i][j];
        }
    }

    for (int i = 0; i <= n+1; i++)
        for (int j = 0; j <= m+1; j++)
            f[i][j] = -1e9;
    f[1][1] = a[1][1];
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (i == 1 && j == 1) continue;
            int best = -1e9;
            if (i > 1) best = max(best, f[i-1][j]);
            if (j > 1) best = max(best, f[i][j-1]);
            f[i][j] = best + a[i][j];
        }
    }

    for (int i = 0; i <= n+1; i++)
        for (int j = 0; j <= m+1; j++)
            g[i][j] = -1e9;
    g[n][m] = a[n][m];
    for (int i = n; i >= 1; i--) {
        for (int j = m; j >= 1; j--) {
            if (i == n && j == m) continue;
            int best = -1e9;
            if (i < n) best = max(best, g[i+1][j]);
            if (j < m) best = max(best, g[i][j+1]);
            g[i][j] = best + a[i][j];
        }
    }
    for (int d = 0; d <= n+m+1; d++) best1[d] = best2[d] = NEG;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            i64 F = 1LL * f[i][j] + g[i][j] - a[i][j];
            int d = i + j, cell = (i - 1) * m + (j - 1);
            if (F > best1[d]) {
                best2[d] = best1[d];
                best1[d] = F;  id1[d] = cell;
            } else if (F > best2[d]) {
                best2[d] = F;
            }
        }
    }

    i64 ans = 4e18;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            i64 through = 1LL * f[i][j] + g[i][j] - a[i][j];
            i64 with_sauce = through - 2LL * a[i][j];
            int d = i + j, cell = (i - 1) * m + (j - 1);
            i64 bypass = (id1[d] == cell) ? best2[d] : best1[d];

            i64 cur = max(with_sauce, bypass);
            ans = min(ans, cur);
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
