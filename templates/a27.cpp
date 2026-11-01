const int MAXN = 100001;
int n, m;
int arr[MAXN];
int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], tot;
int fa[MAXN], siz[MAXN], son[MAXN];
int colorCnt[MAXN];
int ans[MAXN];
int diffColors = 0;
void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}复杂度O(nlogn)
保留重儿子信息，轻儿子记录后删除，最后再整合
void dfs1(int u, int f) {
    fa[u] = f;
    siz[u] = 1;
    son[u] = 0;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f) continue;
        dfs1(v, u);
        siz[u] += siz[v];
        if (son[u] == 0 || siz[son[u]] < siz[v]) {
            son[u] = v;
        }
    }
}
void effect(int u) {
    if (++colorCnt[arr[u]] == 1) {
        ++diffColors;
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa[u]) continue;
        effect(v);
    }
}
void cancel(int u) {
    if (--colorCnt[arr[u]] == 0) {
        --diffColors;
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa[u]) continue;
        cancel(v);
    }
}
void dfs2(int u, int keep) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != fa[u] && v != son[u]) {
            dfs2(v, 0);
        }
    }
    if (son[u]) {
        dfs2(son[u], 1);
    }
    if (++colorCnt[arr[u]] == 1) {
        ++diffColors;
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != fa[u] && v != son[u]) {
            effect(v);
        }
    }
    ans[u] = diffColors;
    if (keep == 0) {
        cancel(u);
    }
}
