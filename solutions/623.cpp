#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100001;

int n, m;
int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], cntg;
int fa[MAXN], dep[MAXN], siz[MAXN], son[MAXN];
int top[MAXN], dfn[MAXN], cntd;
int sum[MAXN << 2], addTag[MAXN << 2];

void addEdge(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void dfs1(int u, int f) {
    fa[u] = f;
    dep[u] = dep[f] + 1;
    siz[u] = 1;
    son[u] = 0;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f) continue;
        dfs1(v, u);
        siz[u] += siz[v];
        if (son[u] == 0 || siz[son[u]] < siz[v]) son[u] = v;
    }
}

void dfs2(int u, int t) {
    top[u] = t;
    dfn[u] = ++cntd;
    if (son[u] == 0) return;
    dfs2(son[u], t);
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != fa[u] && v != son[u]) dfs2(v, v);
    }
}

void up(int i) {
    sum[i] = sum[i << 1] + sum[i << 1 | 1];
}

void lazy(int i, int v, int len) {
    sum[i] += v * len;
    addTag[i] += v;
}

void down(int i, int ln, int rn) {
    if (addTag[i] == 0) return;
    lazy(i << 1, addTag[i], ln);
    lazy(i << 1 | 1, addTag[i], rn);
    addTag[i] = 0;
}

void build(int l, int r, int i) {
    if (l == r) return;
    int mid = (l + r) >> 1;
    build(l, mid, i << 1);
    build(mid + 1, r, i << 1 | 1);
    up(i);
}

void addRange(int jobl, int jobr, int jobv, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        lazy(i, jobv, r - l + 1);
        return;
    }
    int mid = (l + r) >> 1;
    down(i, mid - l + 1, r - mid);
    if (jobl <= mid) addRange(jobl, jobr, jobv, l, mid, i << 1);
    if (jobr > mid) addRange(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
    up(i);
}

int queryPoint(int jobi, int l, int r, int i) {
    if (l == r) return sum[i];
    int mid = (l + r) >> 1;
    down(i, mid - l + 1, r - mid);
    if (jobi <= mid) return queryPoint(jobi, l, mid, i << 1);
    return queryPoint(jobi, mid + 1, r, i << 1 | 1);
}

void pathAdd(int x, int y, int v) {
    while (top[x] != top[y]) {
        if (dep[top[x]] <= dep[top[y]]) {
            addRange(dfn[top[y]], dfn[y], v, 1, n, 1);
            y = fa[top[y]];
        }
        else {
            addRange(dfn[top[x]], dfn[x], v, 1, n, 1);
            x = fa[top[x]];
        }
    }
    if (dfn[x] > dfn[y]) swap(x, y);
    addRange(dfn[x] + 1, dfn[y], v, 1, n, 1);
}

int edgeQuery(int x, int y) {
    int down = max(dfn[x], dfn[y]);
    return queryPoint(down, 1, n, 1);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    for (int i = 1, u, v; i < n; ++i) {
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }

    dfs1(1, 0);
    dfs2(1, 1);
    build(1, n, 1);

    while (m--) {
        char op;
        int x, y;
        cin >> op >> x >> y;
        if (op == 'P') {
            pathAdd(x, y, 1);
        }
        else {
            cout << edgeQuery(x, y) << '\n';
        }
    }

    return 0;
}
