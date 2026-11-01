#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200001;
const int INF = 0x3f3f3f3f;

int n, m;
int arr[MAXN][3];

int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], cntg;
int fa[MAXN], dep[MAXN], siz[MAXN], son[MAXN];
int top[MAXN], dfn[MAXN], cntd;

int sum[MAXN << 2], mx[MAXN << 2], mn[MAXN << 2];
bool revTag[MAXN << 2];

void addEdge(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void dfs1(int u, int f) {
    fa[u] = f;
    dep[u] = dep[f] + 1;
    siz[u] = 1;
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
    int l = i << 1, r = i << 1 | 1;
    sum[i] = sum[l] + sum[r];
    mx[i] = max(mx[l], mx[r]);
    mn[i] = min(mn[l], mn[r]);
}

void applyRev(int i) {
    sum[i] = -sum[i];
    int tmp = mx[i];
    mx[i] = -mn[i];
    mn[i] = -tmp;
    revTag[i] = !revTag[i];
}

void down(int i) {
    if (revTag[i]) {
        applyRev(i << 1);
        applyRev(i << 1 | 1);
        revTag[i] = false;
    }
}

void build(int l, int r, int i) {
    if (l == r) return;
    int mid = (l + r) >> 1;
    build(l, mid, i << 1);
    build(mid + 1, r, i << 1 | 1);
    up(i);
}

void updatePoint(int pos, int val, int l, int r, int i) {
    if (l == r) {
        sum[i] = mx[i] = mn[i] = val;
        return;
    }
    down(i);
    int mid = (l + r) >> 1;
    if (pos <= mid) updatePoint(pos, val, l, mid, i << 1);
    else updatePoint(pos, val, mid + 1, r, i << 1 | 1);
    up(i);
}

void rangeRev(int ql, int qr, int l, int r, int i) {
    if (ql <= l && r <= qr) {
        applyRev(i);
        return;
    }
    down(i);
    int mid = (l + r) >> 1;
    if (ql <= mid) rangeRev(ql, qr, l, mid, i << 1);
    if (qr > mid) rangeRev(ql, qr, mid + 1, r, i << 1 | 1);
    up(i);
}

int querySum(int ql, int qr, int l, int r, int i) {
    if (ql <= l && r <= qr) return sum[i];
    down(i);
    int mid = (l + r) >> 1;
    int ans = 0;
    if (ql <= mid) ans += querySum(ql, qr, l, mid, i << 1);
    if (qr > mid) ans += querySum(ql, qr, mid + 1, r, i << 1 | 1);
    return ans;
}

int queryMax(int ql, int qr, int l, int r, int i) {
    if (ql <= l && r <= qr) return mx[i];
    down(i);
    int mid = (l + r) >> 1;
    int ans = -INF;
    if (ql <= mid) ans = max(ans, queryMax(ql, qr, l, mid, i << 1));
    if (qr > mid) ans = max(ans, queryMax(ql, qr, mid + 1, r, i << 1 | 1));
    return ans;
}

int queryMin(int ql, int qr, int l, int r, int i) {
    if (ql <= l && r <= qr) return mn[i];
    down(i);
    int mid = (l + r) >> 1;
    int ans = INF;
    if (ql <= mid) ans = min(ans, queryMin(ql, qr, l, mid, i << 1));
    if (qr > mid) ans = min(ans, queryMin(ql, qr, mid + 1, r, i << 1 | 1));
    return ans;
}

void edgeUpdate(int eid, int val) {
    int x = arr[eid][0], y = arr[eid][1];
    int down = max(dfn[x], dfn[y]);
    updatePoint(down, val, 1, n, 1);
}

void pathRev(int x, int y) {
    while (top[x] != top[y]) {
        if (dep[top[x]] <= dep[top[y]]) {
            rangeRev(dfn[top[y]], dfn[y], 1, n, 1);
            y = fa[top[y]];
        }
        else {
            rangeRev(dfn[top[x]], dfn[x], 1, n, 1);
            x = fa[top[x]];
        }
    }
    if (dfn[x] > dfn[y]) swap(x, y);
    rangeRev(dfn[x] + 1, dfn[y], 1, n, 1);
}

int pathSum(int x, int y) {
    int ans = 0;
    while (top[x] != top[y]) {
        if (dep[top[x]] <= dep[top[y]]) {
            ans += querySum(dfn[top[y]], dfn[y], 1, n, 1);
            y = fa[top[y]];
        }
        else {
            ans += querySum(dfn[top[x]], dfn[x], 1, n, 1);
            x = fa[top[x]];
        }
    }
    if (dfn[x] > dfn[y]) swap(x, y);
    ans += querySum(dfn[x] + 1, dfn[y], 1, n, 1);
    return ans;
}

int pathMax(int x, int y) {
    int ans = -INF;
    while (top[x] != top[y]) {
        if (dep[top[x]] <= dep[top[y]]) {
            ans = max(ans, queryMax(dfn[top[y]], dfn[y], 1, n, 1));
            y = fa[top[y]];
        }
        else {
            ans = max(ans, queryMax(dfn[top[x]], dfn[x], 1, n, 1));
            x = fa[top[x]];
        }
    }
    if (dfn[x] > dfn[y]) swap(x, y);
    ans = max(ans, queryMax(dfn[x] + 1, dfn[y], 1, n, 1));
    return ans;
}

int pathMin(int x, int y) {
    int ans = INF;
    while (top[x] != top[y]) {
        if (dep[top[x]] <= dep[top[y]]) {
            ans = min(ans, queryMin(dfn[top[y]], dfn[y], 1, n, 1));
            y = fa[top[y]];
        }
        else {
            ans = min(ans, queryMin(dfn[top[x]], dfn[x], 1, n, 1));
            x = fa[top[x]];
        }
    }
    if (dfn[x] > dfn[y]) swap(x, y);
    ans = min(ans, queryMin(dfn[x] + 1, dfn[y], 1, n, 1));
    return ans;
}

void prepare() {
    for (int i = 1; i < n; ++i) {
        addEdge(arr[i][0], arr[i][1]);
        addEdge(arr[i][1], arr[i][0]);
    }
    dfs1(1, 0);
    dfs2(1, 1);
    build(1, n, 1);
    for (int i = 1; i < n; ++i) {
        edgeUpdate(i, arr[i][2]);
    }
}

void solve() {
    cin >> n;
    for (int i = 1; i < n; ++i) {
        cin >> arr[i][0] >> arr[i][1] >> arr[i][2];
        ++arr[i][0]; ++arr[i][1];
    }
    prepare();

    cin >> m;
    string op;
    int x, y;
    while (m--) {
        cin >> op;
        if (op == "C") {
            cin >> x >> y;
            edgeUpdate(x, y);
        }
        else {
            cin >> x >> y;
            ++x; ++y;
            if (op == "N") {
                pathRev(x, y);
            }
            else if (op == "SUM") {
                cout << pathSum(x, y) << '\n';
            }
            else if (op == "MAX") {
                cout << pathMax(x, y) << '\n';
            }
            else { // MIN
                cout << pathMin(x, y) << '\n';
            }
        }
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

const int MAXN = 100001;
const int INF = 0x3f3f3f3f;

int n;
int arr[MAXN][3];

int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], cntg;
int fa[MAXN], dep[MAXN], siz[MAXN], son[MAXN];
int top[MAXN], dfn[MAXN], cntd;

int mx[MAXN << 2];
int addTag[MAXN << 2];
bool updateTag[MAXN << 2];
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
    mx[i] = max(mx[i << 1], mx[i << 1 | 1]);
}

void addLazy(int i, int v) {
    mx[i] += v;
    addTag[i] += v;
}

void updateLazy(int i, int v) {
    mx[i] = v;
    addTag[i] = 0;
    updateTag[i] = true;
    change[i] = v;
}

void down(int i) {
    if (updateTag[i]) {
        updateLazy(i << 1, change[i]);
        updateLazy(i << 1 | 1, change[i]);
        updateTag[i] = false;
    }
    if (addTag[i] != 0) {
        addLazy(i << 1, addTag[i]);
        addLazy(i << 1 | 1, addTag[i]);
        addTag[i] = 0;
    }
}

void build(int l, int r, int i) {
    if (l == r) {
        mx[i] = 0;
        addTag[i] = 0;
        updateTag[i] = false;
        return;
    }
    int mid = (l + r) >> 1;
    build(l, mid, i << 1);
    build(mid + 1, r, i << 1 | 1);
    up(i);
}

void updateRange(int jobl, int jobr, int jobv, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        updateLazy(i, jobv);
        return;
    }
    int mid = (l + r) >> 1;
    down(i);
    if (jobl <= mid) updateRange(jobl, jobr, jobv, l, mid, i << 1);
    if (jobr > mid) updateRange(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
    up(i);
}

void addRange(int jobl, int jobr, int jobv, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        addLazy(i, jobv);
        return;
    }
    int mid = (l + r) >> 1;
    down(i);
    if (jobl <= mid) addRange(jobl, jobr, jobv, l, mid, i << 1);
    if (jobr > mid) addRange(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
    up(i);
}

int queryMax(int jobl, int jobr, int l, int r, int i) {
    if (jobl <= l && r <= jobr) return mx[i];
    int mid = (l + r) >> 1;
    down(i);
    int ans = -INF;
    if (jobl <= mid) ans = max(ans, queryMax(jobl, jobr, l, mid, i << 1));
    if (jobr > mid) ans = max(ans, queryMax(jobl, jobr, mid + 1, r, i << 1 | 1));
    return ans;
}

void edgeUpdate(int ei, int val) {
    int x = arr[ei][0];
    int y = arr[ei][1];
    int down = max(dfn[x], dfn[y]);
    updateRange(down, down, val, 1, n, 1);
}

void pathUpdate(int x, int y, int v) {
    while (top[x] != top[y]) {
        if (dep[top[x]] <= dep[top[y]]) {
            updateRange(dfn[top[y]], dfn[y], v, 1, n, 1);
            y = fa[top[y]];
        } else {
            updateRange(dfn[top[x]], dfn[x], v, 1, n, 1);
            x = fa[top[x]];
        }
    }
    if (dfn[x] > dfn[y]) swap(x, y);
    updateRange(dfn[x] + 1, dfn[y], v, 1, n, 1);
}

void pathAdd(int x, int y, int v) {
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
    addRange(dfn[x] + 1, dfn[y], v, 1, n, 1);
}

int pathMax(int x, int y) {
    int ans = -INF;
    while (top[x] != top[y]) {
        if (dep[top[x]] <= dep[top[y]]) {
            ans = max(ans, queryMax(dfn[top[y]], dfn[y], 1, n, 1));
            y = fa[top[y]];
        } else {
            ans = max(ans, queryMax(dfn[top[x]], dfn[x], 1, n, 1));
            x = fa[top[x]];
        }
    }
    if (dfn[x] > dfn[y]) swap(x, y);
    ans = max(ans, queryMax(dfn[x] + 1, dfn[y], 1, n, 1));
    return ans;
}

void prepare() {
    for (int i = 1; i < n; ++i) {
        addEdge(arr[i][0], arr[i][1]);
        addEdge(arr[i][1], arr[i][0]);
    }
    dfs1(1, 0);
    dfs2(1, 1);
    build(1, n, 1);
    for (int i = 1; i < n; ++i) {
        edgeUpdate(i, arr[i][2]);
    }
}

void solve() {
    cin >> n;
    for (int i = 1; i < n; ++i) {
        cin >> arr[i][0] >> arr[i][1] >> arr[i][2];
    }
    prepare();

    string op;
    while (cin >> op && op != "Stop") {
        if (op == "Change") {
            int x, v;
            cin >> x >> v;
            edgeUpdate(x, v);
        } else if (op == "Cover") {
            int x, y, v;
            cin >> x >> y >> v;
            pathUpdate(x, y, v);
        } else if (op == "Add") {
            int x, y, v;
            cin >> x >> y >> v;
            pathAdd(x, y, v);
        } else { // Max
            int x, y;
            cin >> x >> y;
            cout << pathMax(x, y) << '\n';
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
