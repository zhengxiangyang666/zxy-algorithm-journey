#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MOD = 998244353;
const int MAXN = 2000005;
const int MAXF = (1 << 20) + 5;
int n, q, N, tot;
int sz[MAXN], val[MAXN], dep[MAXN], reg[MAXN], ne[MAXN];
int lo[MAXF], hi[MAXF];
i64 fact[MAXF], inv[MAXF];
i64 ans;
int cnt, bad;
i64 qpow(i64 a, i64 e) {
    i64 r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}
i64 comb(int a, int b) {
    if (b < 0 || b > a) return 0;
    return fact[a] * inv[b] % MOD * inv[a - b] % MOD;
}
void fillNode(int u, int x, int place) {
    int holes = sz[u] - ne[u];
    int already = place ? 0 : 1;
    int avail = (x - 1) - (cnt - already);
    int need = place ? holes - 1 : holes;
    if (need < 0 || avail < need) {
        ans = 0;
        return;
    }
    ans = ans * comb(avail, need) % MOD;
    ans = ans * fact[holes] % MOD;
    cnt += holes;
}
void solve() {
    cin >> n >> q;
    N = 1 << n;
    tot = (1 << (n + 1)) - 1;
    fact[0] = 1;
    for (int i = 1; i <= N; ++i) fact[i] = fact[i - 1] * i % MOD;
    inv[N] = qpow(fact[N], MOD - 2);
    for (int i = N; i >= 1; --i) inv[i - 1] = inv[i] * i % MOD;
    for (int i = 0; i <= tot; ++i) {
        sz[i] = val[i] = dep[i] = reg[i] = ne[i] = 0;
    }
    for (int i = 0; i <= N; ++i) {
        lo[i] = hi[i] = 0;
    }
    dep[1] = 0;
    sz[1] = N;
    for (int i = 2; i <= tot; ++i) {
        dep[i] = dep[i >> 1] + 1;
        sz[i] = 1 << (n - dep[i]);
    }
    bad = 0;
    for (int i = 0; i < q; ++i) {
        int u, x;
        cin >> u >> x;
        if (u < 1 || u > tot || x < 1 || x > N || x < sz[u]) {
            bad = 1;
            continue;
        }
        if (val[u] && val[u] != x) {
            bad = 1;
            continue;
        }
        val[u] = x;
    }
    if (val[1] && val[1] != N) bad = 1;
    val[1] = N;
    for (int u = 1; u <= tot; ++u) {
        if (!val[u]) continue;
        int x = val[u];
        if (!lo[x] || dep[u] > dep[lo[x]]) lo[x] = u;
        if (!hi[x] || dep[u] < dep[hi[x]]) hi[x] = u;
    }
    for (int u = 1; u <= tot; ++u) {
        if (!val[u]) continue;
        int x = val[u];
        int d = lo[x];
        if ((d >> (dep[d] - dep[u])) != u) bad = 1;
        for (int p = u >> 1; p; p >>= 1) {
            if (val[p] && val[p] < val[u]) bad = 1;
        }
    }
    if (bad) {
        cout << 0 << endl;
        return;
    }
    for (int x = 1; x <= N; ++x) {
        if (!lo[x]) continue;
        reg[lo[x]] = 1;
        reg[hi[x]] = 1;
    }
    for (int u = 1; u <= tot; ++u) {
        if (!reg[u] || u == 1) continue;
        int p = u >> 1;
        while (p && !reg[p]) p >>= 1;
        ne[p] += sz[u];
        if (p) ne[p] += sz[u];
    }
    ans = 1;
    cnt = 0;
    for (int x = 1; x <= N; ++x) {
        if (!lo[x]) continue;
        fillNode(lo[x], x, 1);
        if (hi[x] != lo[x]) fillNode(hi[x], x, 0);
        if (!ans) break;
    }
    if (ans) ans = ans * fact[N - cnt] % MOD;
    cout << ans << endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

