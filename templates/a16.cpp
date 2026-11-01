const int MAXN = 50005;
const int LIMIT = 17;
int n, m，num[MAXN]；
int deep[MAXN];
int stjump[MAXN][LIMIT];
int power;
int log2(int n) {
    int ans = 0;
    while ((1 << ans) <= (n >> 1)) ans++;
    return ans;
}
void build(int n) {
    power = log2(n);
    for (int i = 1; i <= n; i++) num[i] = 0;
    cnt = 1;
    for (int i = 1; i <= n; i++) head[i] = 0;
}
void dfs1(int u, int f) {
    deep[u] = deep[f] + 1;
    stjump[u][0] = f;
    for (int p = 1; p <= power; p++) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != f) dfs1(v, u);
    }
}
int lca(int a, int b) {
    if (deep[a] < deep[b]) swap(a, b);
    for (int p = power; p >= 0; p--) {
        if (deep[stjump[a][p]] >= deep[b]) {
            a = stjump[a][p];
        }
    }
    if (a == b) return a;
    for (int p = power; p >= 0; p--) {
        if (stjump[a][p] != stjump[b][p]) {
            a = stjump[a][p];
            b = stjump[b][p];
        }
    }
    return stjump[a][0];
}
void dfs2(int u, int f) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != f) {
            dfs2(v, u);
        }
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != f) {
            num[u] += num[v];
        }
    }
}
       点 int l = lca(u, v);
        int lf = stjump[l][0];
        num[u]++;
        num[v]++;
        num[l]--;
        num[lf]--;
         变num[u]++;
        num[v]++;
        num[l] -= 2;
