#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 998244353;
const int MAXM = 20205;

int n, m, k;
int a[500005], b[500005];
int p[MAXM];
i64 c[105];
i64 f[MAXM];
int g[MAXM];
i64 ans0;
int ans1;

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= n; ++i) cin >> b[i];
    cin >> k;
    for (int i = 1; i <= k; ++i) cin >> c[i];

    for (int i = 1; i <= 2 * m + 2 * k; ++i) p[i] = 0;

    int lim = 0;
    for (int i = 1; i <= n; ++i) {
        lim = max(lim, a[i] + b[i]);
        p[b[i]] = max(p[b[i]], a[i]);
    }

    ans0 = (i64)1e18;
    ans1 = 0;

    for (int x = lim; x <= lim + 2 * k; ++x) {
        for (int i = 0; i <= x; ++i) {
            f[i] = (i64)1e18;
            g[i] = 0;
        }
        f[0] = 0;
        g[0] = 1;

        for (int i = 0; i < x; ++i) {
            int mx = 0;
            for (int j = 1; j <= k && i + j <= x; ++j) {
                mx = max(mx, p[i + j]);
                if (i + j + mx > x) continue;

                if (f[i] + c[j] < f[i + j]) {
                    f[i + j] = f[i] + c[j];
                    g[i + j] = g[i];
                } else if (f[i] + c[j] == f[i + j]) {
                    g[i + j] = (g[i + j] + g[i]) % MOD;
                }
            }
        }

        if (ans0 > f[x]) {
            ans0 = f[x];
            ans1 = g[x];
        } else if (ans0 == f[x]) {
            ans1 = (ans1 + g[x]) % MOD;
        }
    }

    cout << ans0 << " " << ans1 << endl;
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
