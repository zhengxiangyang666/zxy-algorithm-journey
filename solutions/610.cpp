#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 50001;
const int INF = 1000000001;

int n, m;
int arr[MAXN];
int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], cntg;
int fa[MAXN], dep[MAXN], siz[MAXN], son[MAXN];
int top[MAXN], dfn[MAXN], seg[MAXN], cntd;

int mx[MAXN << 2];
int mn[MAXN << 2];
int lprofit[MAXN << 2];
int rprofit[MAXN << 2];
int addTag[MAXN << 2];

struct Info {
    int mx, mn, lpro, rpro;
};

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
    int l = i << 1, r = i << 1 | 1;
    mx[i] = max(mx[l], mx[r]);
    mn[i] = min(mn[l], mn[r]);
    lprofit[i] = max(max(lprofit[l], lprofit[r]), mx[r] - mn[l]);
    rprofit[i] = max(max(rprofit[l], rprofit[r]), mx[l] - mn[r]);
}

void lazy(int i, int v) {
    mx[i] += v;
    mn[i] += v;
    addTag[i] += v;
}

void down(int i) {
    if (addTag[i] != 0) {
        lazy(i << 1, addTag[i]);
        lazy(i << 1 | 1, addTag[i]);
        addTag[i] = 0;
    }
}

void build(int l, int r, int i) {
    if (l == r) {
        mx[i] = mn[i] = arr[seg[l]];
        return;
    }
    int mid = (l + r) >> 1;
    build(l, mid, i << 1);
    build(mid + 1, r, i << 1 | 1);
    up(i);
}

void addRange(int jobl, int jobr, int jobv, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        lazy(i, jobv);
        return;
    }
    down(i);
    int mid = (l + r) >> 1;
    if (jobl <= mid) addRange(jobl, jobr, jobv, l, mid, i << 1);
    if (jobr > mid) addRange(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
    up(i);
}

Info mergeInfo(const Info& a, const Info& b) {
    Info res;
    res.mx = max(a.mx, b.mx);
    res.mn = min(a.mn, b.mn);
    res.lpro = max(max(a.lpro, b.lpro), b.mx - a.mn);
    res.rpro = max(max(a.rpro, b.rpro), a.mx - b.mn);
    return res;
}

Info queryInfo(int jobl, int jobr, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        return {mx[i], mn[i], lprofit[i], rprofit[i]};
    }
    down(i);
    int mid = (l + r) >> 1;
    if (jobr <= mid) return queryInfo(jobl, jobr, l, mid, i << 1);
    if (jobl > mid) return queryInfo(jobl, jobr, mid + 1, r, i << 1 | 1);
    Info left = queryInfo(jobl, jobr, l, mid, i << 1);
    Info right = queryInfo(jobl, jobr, mid + 1, r, i << 1 | 1);
    return mergeInfo(left, right);
}

int compute(int x, int y, int v) {
    int tmpx = x, tmpy = y;
    Info xpath = {-INF, INF, 0, 0};
    Info ypath = {-INF, INF, 0, 0};

    while (top[x] != top[y]) {
        if (dep[top[x]] <= dep[top[y]]) {
            Info cur = queryInfo(dfn[top[y]], dfn[y], 1, n, 1);
            ypath = mergeInfo(cur, ypath);
            y = fa[top[y]];
        } else {
            Info cur = queryInfo(dfn[top[x]], dfn[x], 1, n, 1);
            xpath = mergeInfo(cur, xpath);
            x = fa[top[x]];
        }
    }

    if (dep[x] <= dep[y]) {
        Info cur = queryInfo(dfn[x], dfn[y], 1, n, 1);
        ypath = mergeInfo(cur, ypath);
    } else {
        Info cur = queryInfo(dfn[y], dfn[x], 1, n, 1);
        xpath = mergeInfo(cur, xpath);
    }

    int ans = max(max(xpath.rpro, ypath.lpro), ypath.mx - xpath.mn);
    if (ans < 0) ans = 0;

    x = tmpx;
    y = tmpy;
    while (top[x] != top[y]) {
        if (dep[top[x]] <= dep[top[y]]) {
            addRange(dfn[top[y]], dfn[y], v, 1, n, 1);
            y = fa[top[y]];
        } else {
            addRange(dfn[top[x]], dfn[x], v, 1, n, 1);
            x = fa[top[x]];
        }
    }
    if (dfn[x] > dfn[y]) swap(x, y);
    addRange(dfn[x], dfn[y], v, 1, n, 1);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> arr[i];
    for (int i = 1, u, v; i < n; ++i) {
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }

    dfs1(1, 0);
    dfs2(1, 1);
    build(1, n, 1);

    cin >> m;
    for (int i = 1, x, y, v; i <= m; ++i) {
        cin >> x >> y >> v;
        cout << compute(x, y, v) << '\n';
    }

    return 0;
}
