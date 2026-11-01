#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MOD = 1000000007;

int n, cntb;
int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], cntg;
int dfn[MAXN], cntd;
int from[MAXN];
int all[MAXN], cycle[MAXN];

void addEdge(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

i64 power(i64 x, i64 p) {
    i64 ans = 1;
    while (p) {
        if (p & 1) ans = ans * x % MOD;
        x = x * x % MOD;
        p >>= 1;
    }
    return ans;
}

void dfs(int u) {
    dfn[u] = ++cntd;
    all[cntb]++;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (!dfn[v]) {
            from[v] = u;
            dfs(v);
        } else if (dfn[u] < dfn[v]) {
            cycle[cntb]++;
            for (int i = v; i != u; i = from[i]) {
                cycle[cntb]++;
            }
        }
    }
}

i64 compute() {
    i64 ans = 1;
    for (int i = 1; i <= n; ++i) {
        if (!dfn[i]) {
            ++cntb;
            dfs(i);
            i64 a = power(2, all[cntb]);
            i64 b = power(2, all[cntb] - cycle[cntb] + 1);
            ans = ans * ((a - b + MOD) % MOD) % MOD;
        }
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 1, x; i <= n; ++i) {
        cin >> x;
        addEdge(i, x);
        addEdge(x, i);
    }

    i64 ans = compute();
    cout << ans << '\n';

    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int T, n;
int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], cntg;
int dfn[MAXN], cntd;
int from[MAXN];
bool cycle[MAXN];
i64 siz[MAXN];

void addEdge(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void dfs(int u) {
    dfn[u] = ++cntd;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (!dfn[v]) {
            from[v] = u;
            dfs(v);
        } else if (dfn[u] < dfn[v]) {
            cycle[u] = true;
            for (int i = v; i != u; i = from[i]) {
                cycle[i] = true;
            }
        }
    }
}

void dpOnTree(int u, int fa) {
    siz[u] = 1;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != fa && !cycle[v]) {
            dpOnTree(v, u);
            siz[u] += siz[v];
        }
    }
}

i64 compute() {
    dfs(1);
    i64 ans = 0;
    for (int i = 1; i <= n; ++i) {
        if (cycle[i]) {
            dpOnTree(i, 0);
            ans += siz[i] * (siz[i] - 1) / 2 + siz[i] * (n - siz[i]);
        }
    }
    return ans;
}

void solve() {
    cin >> n;
    cntg = cntd = 0;
    for (int i = 1; i <= n; ++i) {
        head[i] = dfn[i] = 0;
        cycle[i] = false;
    }
    for (int i = 1; i <= n; ++i) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }
    i64 ans = compute();
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
