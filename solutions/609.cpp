#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100001;

int n, m;
int arr[MAXN];

int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], cntg;
int fa[MAXN], dep[MAXN], siz[MAXN], son[MAXN];
int top[MAXN], dfn[MAXN], seg[MAXN], cntd;

int sum[MAXN << 2];
int lcolor[MAXN << 2];
int rcolor[MAXN << 2];
int change[MAXN << 2];

void addEdge(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void dfs1(int u, int f) {
    fa[u] = f;
    dep[u] = dep[f] + 1;
    siz[u] = 1;
    for (int e = head[u], v; e > 0; e = nxt[e]) {
        v = to[e];
        if (v != f) {
            dfs1(v, u);
        }
    }
    for (int e = head[u], v; e > 0; e = nxt[e]) {
        v = to[e];
        if (v != f) {
            siz[u] += siz[v];
            if (son[u] == 0 || siz[son[u]] < siz[v]) {
                son[u] = v;
            }
        }
    }
}

void dfs2(int u, int t) {
    top[u] = t;
    dfn[u] = ++cntd;
    seg[cntd] = u;
    if (son[u] == 0) return;
    dfs2(son[u], t);
    for (int e = head[u], v; e > 0; e = nxt[e]) {
        v = to[e];
        if (v != fa[u] && v != son[u]) {
            dfs2(v, v);
        }
    }
}

void up(int i) {
    sum[i] = sum[i << 1] + sum[i << 1 | 1];
    if (rcolor[i << 1] == lcolor[i << 1 | 1]) {
        sum[i]--;
    }
    lcolor[i] = lcolor[i << 1];
    rcolor[i] = rcolor[i << 1 | 1];
}

void lazy(int i, int v) {
    sum[i] = 1;
    lcolor[i] = v;
    rcolor[i] = v;
    change[i] = v;
}

void down(int i) {
    if (change[i] != 0) {
        lazy(i << 1, change[i]);
        lazy(i << 1 | 1, change[i]);
        change[i] = 0;
    }
}

void build(int l, int r, int i) {
    if (l == r) {
        sum[i] = 1;
        lcolor[i] = arr[seg[l]];
        rcolor[i] = arr[seg[l]];
        return;
    }
    int mid = (l + r) >> 1;
    build(l, mid, i << 1);
    build(mid + 1, r, i << 1 | 1);
    up(i);
}

void update(int ql, int qr, int v, int l, int r, int i) {
    if (ql <= l && r <= qr) {
        lazy(i, v);
        return;
    }
    down(i);
    int mid = (l + r) >> 1;
    if (ql <= mid) update(ql, qr, v, l, mid, i << 1);
    if (qr > mid) update(ql, qr, v, mid + 1, r, i << 1 | 1);
    up(i);
}

int query(int ql, int qr, int l, int r, int i) {
    if (ql <= l && r <= qr) {
        return sum[i];
    }
    down(i);
    int mid = (l + r) >> 1;
    if (qr <= mid) {
        return query(ql, qr, l, mid, i << 1);
    }
    if (ql > mid) {
        return query(ql, qr, mid + 1, r, i << 1 | 1);
    }
    int ans = query(ql, qr, l, mid, i << 1) + query(ql, qr, mid + 1, r, i << 1 | 1);
    if (rcolor[i << 1] == lcolor[i << 1 | 1]) {
        ans--;
    }
    return ans;
}

int pointColor(int pos, int l, int r, int i) {
    if (l == r) {
        return lcolor[i];
    }
    down(i);
    int mid = (l + r) >> 1;
    if (pos <= mid) {
        return pointColor(pos, l, mid, i << 1);
    }
    return pointColor(pos, mid + 1, r, i << 1 | 1);
}

void pathUpdate(int x, int y, int v) {
    while (top[x] != top[y]) {
        if (dep[top[x]] <= dep[top[y]]) {
            update(dfn[top[y]], dfn[y], v, 1, n, 1);
            y = fa[top[y]];
        }
        else {
            update(dfn[top[x]], dfn[x], v, 1, n, 1);
            x = fa[top[x]];
        }
    }
    if (dfn[x] > dfn[y]) swap(x, y);
    update(dfn[x], dfn[y], v, 1, n, 1);
}

int pathColors(int x, int y) {
    int ans = 0;
    while (top[x] != top[y]) {
        if (dep[top[x]] <= dep[top[y]]) {
            ans += query(dfn[top[y]], dfn[y], 1, n, 1);
            int sonC = pointColor(dfn[top[y]], 1, n, 1);
            int faC = pointColor(dfn[fa[top[y]]], 1, n, 1);
            if (sonC == faC) ans--;
            y = fa[top[y]];
        }
        else {
            ans += query(dfn[top[x]], dfn[x], 1, n, 1);
            int sonC = pointColor(dfn[top[x]], 1, n, 1);
            int faC = pointColor(dfn[fa[top[x]]], 1, n, 1);
            if (sonC == faC) ans--;
            x = fa[top[x]];
        }
    }
    if (dfn[x] > dfn[y]) swap(x, y);
    ans += query(dfn[x], dfn[y], 1, n, 1);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> arr[i];
    for (int i = 1, u, v; i < n; ++i) {
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }
    dfs1(1, 0);
    dfs2(1, 1);
    build(1, n, 1);

    string op;
    int x, y, z;
    while (m--) {
        cin >> op >> x >> y;
        if (op == "C") {
            cin >> z;
            pathUpdate(x, y, z);
        }
        else {
            cout << pathColors(x, y) << '\n';
        }
    }
    return 0;
}
