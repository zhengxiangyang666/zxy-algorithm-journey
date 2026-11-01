#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
const int MAXP = 20;
const int MAXT = MAXN * MAXP;

int n, m, s;
int arr[MAXN];
int sorted[MAXN];

int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], cntg;
int root[MAXN];
int lc[MAXT], rc[MAXT], sz[MAXT];
int cntt;

int dep[MAXN];
int stjump[MAXN][MAXP];

int getRank(int num) {
    return lower_bound(sorted + 1, sorted + s + 1, num) - sorted;
}

int build(int l, int r) {
    int rt = ++cntt;
    sz[rt] = 0;
    if (l < r) {
        int mid = (l + r) >> 1;
        lc[rt] = build(l, mid);
        rc[rt] = build(mid + 1, r);
    }
    return rt;
}

void addEdge(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

int insert(int pos, int l, int r, int rt) {
    int cur = ++cntt;
    lc[cur] = lc[rt];
    rc[cur] = rc[rt];
    sz[cur] = sz[rt] + 1;
    if (l < r) {
        int mid = (l + r) >> 1;
        if (pos <= mid) {
            lc[cur] = insert(pos, l, mid, lc[rt]);
        } else {
            rc[cur] = insert(pos, mid + 1, r, rc[rt]);
        }
    }
    return cur;
}

int queryKth(int k, int l, int r, int u, int v, int lca, int lcafa) {
    if (l == r) return l;
    int mid = (l + r) >> 1;
    int lsize = sz[lc[u]] + sz[lc[v]] - sz[lc[lca]] - sz[lc[lcafa]];
    if (lsize >= k) {
        return queryKth(k, l, mid, lc[u], lc[v], lc[lca], lc[lcafa]);
    } else {
        return queryKth(k - lsize, mid + 1, r, rc[u], rc[v], rc[lca], rc[lcafa]);
    }
}

void dfs(int u, int f) {
    root[u] = insert(getRank(arr[u]), 1, s, root[f]);
    dep[u] = dep[f] + 1;
    stjump[u][0] = f;
    for (int p = 1; p < MAXP; ++p) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != f) dfs(v, u);
    }
}

int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    for (int p = MAXP - 1; p >= 0; --p) {
        if (dep[stjump[a][p]] >= dep[b]) {
            a = stjump[a][p];
        }
    }
    if (a == b) return a;
    for (int p = MAXP - 1; p >= 0; --p) {
        if (stjump[a][p] != stjump[b][p]) {
            a = stjump[a][p];
            b = stjump[b][p];
        }
    }
    return stjump[a][0];
}

int pathKth(int u, int v, int k) {
    int l = lca(u, v);
    int rank = queryKth(k, 1, s, root[u], root[v], root[l], root[stjump[l][0]]);
    return sorted[rank];
}

void prepare() {
    for (int i = 1; i <= n; ++i) sorted[i] = arr[i];
    sort(sorted + 1, sorted + n + 1);
    s = unique(sorted + 1, sorted + n + 1) - (sorted + 1);
    root[0] = build(1, s);
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> arr[i];
    prepare();
    for (int i = 1, u, v; i < n; ++i) {
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }
    dfs(1, 0);
    int lastAns = 0;
    while (m--) {
        int u, v, k;
        cin >> u >> v >> k;
        u ^= lastAns;
        lastAns = pathKth(u, v, k);
        cout << lastAns << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 300005;
const int MAXT = MAXN * 22;

int n, m, depth;

int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], cntg;
int root[MAXN];
int lc[MAXT], rc[MAXT];
i64 sum[MAXT];
int tot;

int dep[MAXN], sz[MAXN], dfn[MAXN], cntd;

void addEdge(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

int build(int l, int r) {
    int rt = ++tot;
    sum[rt] = 0;
    if (l < r) {
        int mid = (l + r) >> 1;
        lc[rt] = build(l, mid);
        rc[rt] = build(mid + 1, r);
    }
    return rt;
}

int update(int pos, i64 val, int l, int r, int rt) {
    int cur = ++tot;
    lc[cur] = lc[rt];
    rc[cur] = rc[rt];
    sum[cur] = sum[rt] + val;
    if (l < r) {
        int mid = (l + r) >> 1;
        if (pos <= mid) {
            lc[cur] = update(pos, val, l, mid, lc[rt]);
        }
        else {
            rc[cur] = update(pos, val, mid + 1, r, rc[rt]);
        }
    }
    return cur;
}

i64 query(int ql, int qr, int l, int r, int u, int v) {
    if (ql <= l && r <= qr) {
        return sum[v] - sum[u];
    }
    int mid = (l + r) >> 1;
    i64 ans = 0;
    if (ql <= mid) {
        ans += query(ql, qr, l, mid, lc[u], lc[v]);
    }
    if (qr > mid) {
        ans += query(ql, qr, mid + 1, r, rc[u], rc[v]);
    }
    return ans;
}

void dfs1(int u, int f) {
    dep[u] = dep[f] + 1;
    depth = max(depth, dep[u]);
    sz[u] = 1;
    dfn[u] = ++cntd;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != f) {
            dfs1(v, u);
        }
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != f) {
            sz[u] += sz[v];
        }
    }
}

void dfs2(int u, int f) {
    root[dfn[u]] = update(dep[u], sz[u] - 1, 1, depth, root[dfn[u] - 1]);
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != f) {
            dfs2(v, u);
        }
    }
}

void prepare() {
    depth = 0;
    dep[0] = 0;
    dfs1(1, 0);
    root[0] = build(1, depth);
    dfs2(1, 0);
}

i64 compute(int a, int k) {
    i64 ans = 1LL * (sz[a] - 1) * min(k, dep[a] - 1);
    int l = dep[a] + 1;
    int r = min(depth, dep[a] + k);
    if (l <= r) {
        ans += query(l, r, 1, depth, root[dfn[a] - 1], root[dfn[a] + sz[a] - 1]);
    }
    return ans;
}

void solve() {
    cin >> n >> m;
    for (int i = 1, u, v; i < n; ++i) {
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }
    prepare();
    while (m--) {
        int a, k;
        cin >> a >> k;
        cout << compute(a, k) << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
