#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100001;

int n, m;
int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int cntg = 0;

int fa[MAXN];
int dep[MAXN];
int siz[MAXN];
int son[MAXN];
int top[MAXN];
int dfn[MAXN];
int cntd = 0;

int sum[MAXN << 2];
bool lazyFlag[MAXN << 2];
int lazyVal[MAXN << 2];

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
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
        if (v != fa[u] && v != son[u]) {
            dfs2(v, v);
        }
    }
}

void up(int i) {
    sum[i] = sum[i << 1] + sum[i << 1 | 1];
}

void lazy(int i, int v, int len) {
    sum[i] = v * len;
    lazyFlag[i] = true;
    lazyVal[i] = v;
}

void down(int i, int ln, int rn) {
    if (lazyFlag[i]) {
        lazy(i << 1, lazyVal[i], ln);
        lazy(i << 1 | 1, lazyVal[i], rn);
        lazyFlag[i] = false;
    }
}

void update(int jobl, int jobr, int jobv, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        lazy(i, jobv, r - l + 1);
        return;
    }
    int mid = (l + r) >> 1;
    down(i, mid - l + 1, r - mid);
    if (jobl <= mid) update(jobl, jobr, jobv, l, mid, i << 1);
    if (jobr > mid) update(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
    up(i);
}

int query(int jobl, int jobr, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        return sum[i];
    }
    int mid = (l + r) >> 1;
    down(i, mid - l + 1, r - mid);
    int ans = 0;
    if (jobl <= mid) ans += query(jobl, jobr, l, mid, i << 1);
    if (jobr > mid) ans += query(jobl, jobr, mid + 1, r, i << 1 | 1);
    return ans;
}

void pathUpdate(int x, int v) {
    int y = 1;
    while (top[x] != top[y]) {
        if (dep[top[x]] <= dep[top[y]]) {
            update(dfn[top[y]], dfn[y], v, 1, n, 1);
            y = fa[top[y]];
        } else {
            update(dfn[top[x]], dfn[x], v, 1, n, 1);
            x = fa[top[x]];
        }
    }
    if (dfn[x] > dfn[y]) swap(x, y);
    update(dfn[x], dfn[y], v, 1, n, 1);
}

int install(int x) {
    int pre = sum[1];
    pathUpdate(x, 1);
    int post = sum[1];
    return abs(post - pre);
}

int uninstall(int x) {
    int pre = sum[1];
    update(dfn[x], dfn[x] + siz[x] - 1, 0, 1, n, 1);
    int post = sum[1];
    return abs(post - pre);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int u = 2, v; u <= n; ++u) {
        cin >> v;
        ++v;
        addEdge(v, u);
    }

    dfs1(1, 0);
    dfs2(1, 1);

    cin >> m;
    string op;
    int x;
    while (m--) {
        cin >> op >> x;
        ++x;
        if (op == "install") {
            cout << install(x) << '\n';
        } else {
            cout << uninstall(x) << '\n';
        }
    }

    return 0;
}
