#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int V = 3000;
const int MOD = 998244353;

int rad[V + 1], pw[V + 1];
int f[V + 1][V + 1];
int cnt[V + 1], pre[V + 1];

void init() {
    for (int i = 1; i <= V; ++i) rad[i] = 1;
    for (int i = 2; i <= V; ++i)
        if (rad[i] == 1)
            for (int j = i; j <= V; j += i) rad[j] *= i;

    pw[0] = 1;
    for (int i = 1; i <= V; ++i) pw[i] = (i64)pw[i - 1] * 2 % MOD;

    for (int x = 1; x <= V; ++x) {
        f[x][x] = x;
        f[1][x] = 1;
    }
    for (int x = 2; x <= V; ++x)
        for (int y = x + 1; y <= V; ++y)
            f[x][y] = (x % rad[y] == 0) ? f[x - 1][y - 1] : f[x][y - 1];
}

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) cnt[i] = 0;
    for (int i = 1; i <= n; ++i) {
        int v;
        cin >> v;
        ++cnt[v];
    }

    pre[0] = 0;
    for (int i = 1; i <= n; ++i) pre[i] = pre[i - 1] + cnt[i];

    i64 ans = 0;
    for (int x = 1; x <= n; ++x) {
        if (!cnt[x]) continue;
        ans = (ans + (i64)x * (pw[cnt[x]] - 1)) % MOD;
        for (int y = x + 1; y <= n; ++y) {
            if (!cnt[y]) continue;
            i64 mid = pre[y - 1] - pre[x];
            i64 ways = (i64)(pw[cnt[x]] - 1) * (pw[cnt[y]] - 1) % MOD * pw[mid] % MOD;
            ans = (ans + ways * f[x][y]) % MOD;
        }
    }
    cout << ans % MOD << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    init();
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
