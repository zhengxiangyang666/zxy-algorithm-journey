#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const i64 MOD = 1000000007;

vector<int> g[MAXN];
i64 siz[MAXN];
i64 ans = 0;
int n, k;

i64 modpow(i64 a, i64 e) {
    i64 res = 1;
    while (e) {
        if (e & 1) res = res * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return res;
}

void dfs(int u, int fa) {
    siz[u] = 1;
    for (int v : g[u]) {
        if (v == fa) continue;
        dfs(v, u);
        siz[u] += siz[v];
        ans = (ans + siz[v] * (n - siz[v]) * 2) % MOD;
    }
    ans = (ans + n - 1) % MOD;
}

void solve() {
    cin >> n >> k;
    for (int i = 2; i <= n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    if (k == 1 || k > 2) {
        cout << 1 << endl;
        return;
    }

    dfs(1, 0);
    i64 inv = modpow(1LL * n * (n - 1) % MOD, MOD - 2);
    cout << ans * inv % MOD << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
