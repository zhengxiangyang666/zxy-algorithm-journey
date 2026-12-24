#include <bits/stdc++.h>
using namespace std;
typedef long long i64;
const int N = 600005;
const i64 MOD = 998244353;
int n;
bool has[N];
i64 dp[N][8][3];

int pc(int x) {
    int r = 0;
    for (; x; x &= x - 1) r++;
    return r;
}

void solve() {
    cin >> n;
    int mx = 0;
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        has[x] = 1;
        mx = max(mx, x);
    }
    for (int x = mx; x >= 0; x--)
        for (int m = 0; m < 8; m++)
            for (int c = 0; c < 3; c++) dp[x][m][c] = 0;
    dp[mx][0][0] = 1;
    for (int v = mx; v >= 1; v--) {
        bool in = has[v];
        has[v] = 0;
        for (int m = 0; m < 8; m++)
            for (int c = 0; c < 3; c++) {
                i64 val = dp[v][m][c];
                dp[v - 1][(m << 1) & 7][c] = (dp[v - 1][(m << 1) & 7][c] + val) % MOD;
                if (in) {
                    int c1 = pc(m) == 2 ? c : c + 1;
                    if (c1 < 3)
                        dp[v - 1][((m << 1) | 1) & 7][c1] = (dp[v - 1][((m << 1) | 1) & 7][c1] + val) % MOD;
                }
            }
    }
    i64 ans = MOD - 1;
    for (int m = 0; m < 8; m++)
        for (int c = 0; c < 3; c++) ans = (ans + dp[0][m][c]) % MOD;
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
