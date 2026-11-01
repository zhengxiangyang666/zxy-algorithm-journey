#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 2005;
const int MAXM = 2005;
const double INF = 1e18;
int n, m, P;
int a[MAXN], b[MAXN], c[MAXN], d[MAXN], e[MAXN];
double dp[MAXN][4][MAXM];

void solve() {
    cin >> n >> m >> P;
    for (int i = 1; i <= n; ++i) cin >> a[i] >> b[i] >> c[i] >> d[i] >> e[i];
    double pa = P / 100.0, pb = 1.0 - pa;
    for (int k = 0; k < 4; ++k)
        for (int j = 0; j <= m; ++j) dp[n + 1][k][j] = 0;
    for (int i = n; i >= 1; --i) {
        for (int mask = 0; mask < 4; ++mask) {
            for (int j = 0; j <= m; ++j) {
                double best = -INF;
                if (j >= b[i]) {
                    double v1 = dp[i + 1][mask | 1][j - b[i]];
                    double v2 = dp[i + 1][mask | 2][j - b[i]];
                    if (v1 > -1e17 && v2 > -1e17)
                        best = max(best, a[i] + pa * v1 + pb * v2);
                }
                if (mask == 3) {
                    if (j >= d[i] + e[i]) {
                        double v = dp[i + 1][0][j - d[i] - e[i]];
                        if (v > -1e17) best = max(best, c[i] + v);
                    }
                } else {
                    if (j >= d[i]) {
                        double v1 = dp[i + 1][mask | 1][j - d[i]];
                        double v2 = dp[i + 1][mask | 2][j - d[i]];
                        if (v1 > -1e17 && v2 > -1e17)
                            best = max(best, c[i] + pa * v1 + pb * v2);
                    }
                }
                dp[i][mask][j] = best;
            }
        }
    }
    cout << fixed << setprecision(10) << dp[1][0][m] << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
