#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MOD = 998244353;
const int MAXN = 1000005;
int n;
i64 s[MAXN], t[MAXN], ans;
vector<int> g[MAXN];
i64 qpow(i64 a, i64 b) {
    i64 c = 1;
    while (b) {
        if (b & 1) c = c * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return c;
}
void dfs(int x, int fa) {
    s[x] = 1; t[x] = 0;
    i64 s2 = 0;
    for (int v : g[x]) {
        if (v == fa) continue;
        dfs(v, x);
        s[x] += s[v];
        t[x] = (t[x] + t[v]) % MOD;
        s2 = (s2 + t[v] * t[v]) % MOD;
    }
    ans = (ans + t[x] * t[x] - s2) % MOD;
    ans = (ans + s[x] * s[x] % MOD * (n - s[x]) % MOD * (n - s[x])) % MOD;
    ans = (ans + 2 * (n - s[x]) % MOD * (n - s[x]) % MOD * t[x]) % MOD;
    t[x] = (t[x] + s[x] * s[x]) % MOD;
}
void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) g[i].clear();
    for (int i = 1; i < n; ++i) {
        int u, v; cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    ans = 0;
    dfs(1, 0);
    i64 total = 1LL * n * (n - 1) / 2 % MOD;
    i64 inv = qpow(total, MOD - 2);
    i64 inv2 = inv * inv % MOD;
    ans = (ans * inv2 % MOD + MOD) % MOD;
    cout << ans << '\n';
}
int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int T; cin >> T;
    while (T--) solve();
    return 0;
}
