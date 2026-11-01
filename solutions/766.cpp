#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 2e5 + 5;

int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], cntg;
int fa[MAXN], siz[MAXN], a[MAXN];
i64 val[MAXN];
vector< set< pair<int,int> > > son;

void addEdge(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void dfs1(int u, int f) {
    fa[u] = f;
    siz[u] = 1;
    val[u] = a[u];
    for (int e = head[u], v; e; e = nxt[e]) {
        v = to[e];
        if (v == f) continue;
        dfs1(v, u);
        siz[u] += siz[v];
        val[u] += val[v];
        son[u].insert({-siz[v], v});
    }
}

void clear(int n) {
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        son[i].clear();
    }
    cntg = 0;
}

void solve() {
    int n, m;
    cin >> n >> m;
    son.resize(n + 1);
    clear(n);

    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }

    dfs1(1, 0);

    while (m--) {
        int t, x;
        cin >> t >> x;
        if (t == 1) {
            cout << val[x] << '\n';
        } else {
            if (son[x].empty()) continue;
            int heavy = son[x].begin()->second;
            int fx = fa[x];

            int oldsz = siz[x], oldval = val[x];
            int oldhs = siz[heavy], oldhv = val[heavy];

            siz[heavy] = oldsz;
            val[heavy] = oldval;
            siz[x] = oldsz - oldhs;
            val[x] = oldval - oldhv;

            fa[x] = heavy;
            fa[heavy] = fx;

            if (fx != 0) {
                son[fx].erase({-oldsz, x});
                son[fx].insert({-siz[heavy], heavy});
            }
            son[x].erase({-oldhs, heavy});
            son[heavy].insert({-siz[x], x});
        }
    }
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
