#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], tot;
int dfn[MAXN], cntd;
int from[MAXN];
bool cycle[MAXN];
i64 siz[MAXN];
int n;

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs(int u) {
    dfn[u] = ++cntd;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (!dfn[v]) {
            from[v] = u;
            dfs(v);
        }
        else if (dfn[u] < dfn[v]) {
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
    tot = cntd = 0;
    for (int i = 1; i <= n; ++i) {
        head[i] = dfn[i] = 0;
        cycle[i] = false;
    }
    for (int i = 1, u, v; i <= n; ++i) {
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

    int T;
    cin >> T;
    while (T--) {
        cin >> n;
        solve();
    }
    return 0;
}
