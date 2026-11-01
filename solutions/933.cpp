#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 2000005;
const int MOD = 998244353;

int n, sz[MAXN];
vector<int> e[MAXN];
vector<int> blk;          // 每块的大小，根块总在最后

void dfs(int u, int fa) {
    sz[u] = 1;
    for (int v : e[u]) {
        if (v == fa) continue;
        dfs(v, u);
        sz[u] += sz[v];
    }
    if (sz[u] % 2 == 0) {     // 白点：自己是一块的根
        blk.push_back(sz[u]);
        sz[u] = 0;            // 与父亲切断，别让父亲统计
    }
}

i64 fact[MAXN], inv[MAXN];

void solve() {
    cin >> n;
    for (int i = 0; i <= n + 1; ++i) e[i].clear();
    for (int i = 1; i < n; ++i) {
        int u, v; cin >> u >> v;
        e[u].push_back(v);
        e[v].push_back(u);
    }
    blk.clear();
    dfs(1, 0);
    if (sz[1] > 0) blk.push_back(sz[1]); 
    int K = blk.size();
    if (K == 1) { cout << 1 << '\n'; return; }

    i64 r = blk.back();                    //入的那块
wo    i64 P = 1, sum = 0;
    for (int i = 0; i < K - 1; ++i) {
        P = P * blk[i] % MOD;
        sum = (sum + inv[blk[i]]) % MOD;
    }
    i64 ans = r % MOD * fact[K - 2] % MOD * P % MOD * P % MOD * sum % MOD;
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    fact[0] = 1;
    for (int i = 1; i < MAXN; ++i) fact[i] = fact[i - 1] * i % MOD;
    inv[1] = 1;
    for (int i = 2; i < MAXN; ++i) inv[i] = (MOD - MOD / i) * inv[MOD % i] % MOD;

    int T; cin >> T;
    while (T--) solve();
    return 0;
}
