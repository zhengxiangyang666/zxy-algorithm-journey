#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100001;
const int INF = 0x3f3f3f3f;

int n, m;
int arr[MAXN];

int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], cntg;
int fa[MAXN], dep[MAXN], siz[MAXN], son[MAXN];
int top[MAXN], dfn[MAXN], seg[MAXN], cntd;

int segMin[MAXN << 2];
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
    segMin[i] = min(segMin[i << 1], segMin[i << 1 | 1]);
}

void lazy(int i, int v) {
    segMin[i] = v;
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
        segMin[i] = arr[seg[l]];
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
        return segMin[i];
    }
    down(i);
    int mid = (l + r) >> 1;
    int ans = INF;
    if (ql <= mid) ans = min(ans, query(ql, qr, l, mid, i << 1));
    if (qr > mid) ans = min(ans, query(ql, qr, mid + 1, r, i << 1 | 1));
    return ans;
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

int findSon(int root, int u) {
    while (top[root] != top[u]) {
        if (fa[top[root]] == u) {
            return top[root];
        }
        root = fa[top[root]];
    }
    return son[u];
}

int treeQuery(int root, int u) {
    if (root == u) {
        return segMin[1];
    }
    else if (dfn[root] < dfn[u] || dfn[u] + siz[u] <= dfn[root]) {
        return query(dfn[u], dfn[u] + siz[u] - 1, 1, n, 1);
    }
    else {
        int uson = findSon(root, u);
        int ans = query(1, dfn[uson] - 1, 1, n, 1);
        if (dfn[uson] + siz[uson] <= n) {
            ans = min(ans, query(dfn[uson] + siz[uson], n, 1, n, 1));
        }
        return ans;
    }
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
    for (int i = 1; i <= n; ++i) cin >> arr[i];

    dfs1(1, 0);
    dfs2(1, 1);
    build(1, n, 1);

    int root;
    cin >> root;
    int op, x, y, v;
    while (m--) {
        cin >> op;
        if (op == 1) {
            cin >> root;
        }
        else if (op == 2) {
            cin >> x >> y >> v;
            pathUpdate(x, y, v);
        }
        else {
            cin >> x;
            cout << treeQuery(root, x) << '\n';
        }
    }

    return 0;
}
