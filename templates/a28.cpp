const int MAXN = 100001;支持子树增加查询，路径增加查询
int n, m, root, MOD;
int arr[MAXN];
int head[MAXN],nxt[MAXN << 1],to[MAXN << 1],cntg = 0;
int fa[MAXN];
int dep[MAXN];
int siz[MAXN];
int son[MAXN];
int top[MAXN];
int dfn[MAXN];
int seg[MAXN];
int cntd = 0;
i64 sum[MAXN << 2];
i64 addTag[MAXN << 2];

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
    if (son[u] == 0) {
        return;
    }
    dfs2(son[u], t);
    for (int e = head[u], v; e > 0; e = nxt[e]) {
        v = to[e];
        if (v != fa[u] && v != son[u]) {
            dfs2(v, v);
        }
    }
}
void up(int i) {
    sum[i] = (sum[i << 1] + sum[i << 1 | 1]) % MOD;
}
void lazy(int i, i64 v, int len) {
    sum[i] = (sum[i] + v * len) % MOD;
    addTag[i] = (addTag[i] + v) % MOD;
}
void down(int i, int ln, int rn) {
    if (addTag[i] != 0) {
        lazy(i << 1, addTag[i], ln);
        lazy(i << 1 | 1, addTag[i], rn);
        addTag[i] = 0;
    }
}
void build(int l, int r, int i) {
    if (l == r) {
        sum[i] = arr[seg[l]] % MOD;
    } else {
        int mid = (l + r) / 2;
        build(l, mid, i << 1);
        build(mid + 1, r, i << 1 | 1);
        up(i);
    }
}
void add(int jobl, int jobr, int jobv, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        lazy(i, jobv, r - l + 1);
    } else {
        int mid = (l + r) / 2;
        down(i, mid - l + 1, r - mid);
        if (jobl <= mid) {
            add(jobl, jobr, jobv, l, mid, i << 1);
        }
        if (jobr > mid) {
            add(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
        }
        up(i);
    }
}
i64 query(int jobl, int jobr, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        return sum[i];
    }
    int mid = (l + r) / 2;
    down(i, mid - l + 1, r - mid);
    i64 ans = 0;
    if (jobl <= mid) {
        ans = (ans + query(jobl, jobr, l, mid, i << 1)) % MOD;
    }
    if (jobr > mid) {
        ans = (ans + query(jobl, jobr, mid + 1, r, i << 1 | 1)) % MOD;
    }
    return ans;
}
void pathAdd(int x, int y, int v) {
    while (top[x] != top[y]) {
        if (dep[top[x]] <= dep[top[y]]) {
            add(dfn[top[y]], dfn[y], v, 1, n, 1);
            y = fa[top[y]];
        } else {
            add(dfn[top[x]], dfn[x], v, 1, n, 1);
            x = fa[top[x]];
        }
    }
    add(min(dfn[x], dfn[y]), max(dfn[x], dfn[y]), v, 1, n, 1);
}

void subtreeAdd(int x, int v) {
    add(dfn[x], dfn[x] + siz[x] - 1, v, 1, n, 1);
}
i64 pathSum(int x, int y) {
    i64 ans = 0;
    while (top[x] != top[y]) {
        if (dep[top[x]] <= dep[top[y]]) {
            ans = (ans + query(dfn[top[y]], dfn[y], 1, n, 1)) % MOD;
            y = fa[top[y]];
        } else {
            ans = (ans + query(dfn[top[x]], dfn[x], 1, n, 1)) % MOD;
            x = fa[top[x]];
        }
    }
    ans = (ans + query(min(dfn[x], dfn[y]), max(dfn[x], dfn[y]), 1, n, 1)) % MOD;
    return ans;
}
i64 subtreeSum(int x) {
    return query(dfn[x], dfn[x] + siz[x] - 1, 1, n, 1);
}
int lca(int a, int b) {
    while (top[a] != top[b]) {
        if (dep[top[a]] <= dep[top[b]]) {
            b = fa[top[b]];
        } else {
            a = fa[top[a]];
        }
    }
    return dep[a] <= dep[b] ? a : b;
}
    dfs1(root, 0);
    dfs2(root, root);
    build(1, n, 1);
