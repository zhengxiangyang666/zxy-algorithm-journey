#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int N = 100009;
i64 a[N], f[N][2], g[N];

void solve() {
    int n, k, p, q;
    cin >> n >> k >> p >> q;
    for (int i = 1; i <= n; ++i) cin >> a[i];

    for (int i = 1; i <= n; ++i) {
        f[i][0] = (a[i] % p) % q;
        f[i][1] = (a[i] % q) % p;
    }

    g[0] = 0;
    for (int i = 1; i <= n; ++i) {
        g[i] = g[i - 1] + min(f[i][0], f[i][1]);
    }

    for (int i = 1; i <= n; ++i) {
        f[i][0] += f[i - 1][0];
        f[i][1] += f[i - 1][1];
    }

    i64 ans = (1LL << 62);
    for (int i = k; i <= n; ++i) {
        i64 sumB = f[i][0] - f[i - k][0];
        i64 sumC = f[i][1] - f[i - k][1];
        i64 inside = min(sumB, sumC);
        i64 outside = g[i - k] + (g[n] - g[i]);
        ans = min(ans, inside + outside);
    }

    cout << ans << endl;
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
