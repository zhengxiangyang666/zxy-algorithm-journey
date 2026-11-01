#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 2e3 + 5;
int a[MAXN][MAXN];
i64 sum[MAXN][MAXN];       
i64 prefix1[MAXN][MAXN];   
i64 prefix2[MAXN][MAXN];   
void solve() {
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
    }
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            sum[i][j] = sum[i - 1][j] + sum[i][j - 1] - sum[i - 1][j - 1] + a[i][j];
            prefix1[i][j] = prefix1[i - 1][j] + prefix1[i][j - 1] - prefix1[i - 1][j - 1] + 1LL * a[i][j] * i;
            prefix2[i][j] = prefix2[i - 1][j] + prefix2[i][j - 1] - prefix2[i - 1][j - 1] + 1LL * a[i][j] * j;
        }
    }
    while (q--) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        int width = y2 - y1 + 1;
        i64 S1 = sum[x2][y2] - sum[x1 - 1][y2] - sum[x2][y1 - 1] + sum[x1 - 1][y1 - 1];
        i64 Sr = prefix1[x2][y2] - prefix1[x1 - 1][y2] - prefix1[x2][y1 - 1] + prefix1[x1 - 1][y1 - 1];
        i64 Sc = prefix2[x2][y2] - prefix2[x1 - 1][y2] - prefix2[x2][y1 - 1] + prefix2[x1 - 1][y1 - 1];
        i64 ans = width * Sr + Sc + (1 - width * x1 - y1) * S1;
        cout << ans << '\n';
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
