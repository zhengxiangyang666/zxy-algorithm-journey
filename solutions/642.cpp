#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
const int MAXT = MAXN * 40;

int n, m, q;
int father[MAXN], sz[MAXN];
int root[MAXN];
int ls[MAXT], rs[MAXT], siz[MAXT], tot;
int pos[MAXN]; 

void pushUp(int i) {
    siz[i] = siz[ls[i]] + siz[rs[i]];
}

int add(int val, int l, int r, int i) {
    int rt = i;
    if (rt == 0) rt = ++tot;
    if (l == r) {
        siz[rt]++;
    }
    else {
        int mid = (l + r) >> 1;
        if (val <= mid) {
            ls[rt] = add(val, l, mid, ls[rt]);
        }
        else {
            rs[rt] = add(val, mid + 1, r, rs[rt]);
        }
        pushUp(rt);
    }
    return rt;
}

int mergeTree(int l, int r, int a, int b) {
    if (a == 0 || b == 0) return a + b;
    if (l == r) {
        siz[a] += siz[b];
    }
    else {
        int mid = (l + r) >> 1;
        ls[a] = mergeTree(l, mid, ls[a], ls[b]);
        rs[a] = mergeTree(mid + 1, r, rs[a], rs[b]);
        pushUp(a);
    }
    return a;
}

int queryKth(int k, int l, int r, int rt) {
    if (rt == 0 || k > siz[rt]) return -1;
    if (l == r) return l; 
    int mid = (l + r) >> 1;
    int leftSize = siz[ls[rt]];
    if (k <= leftSize) {
        return queryKth(k, l, mid, ls[rt]);
    }
    else {
        return queryKth(k - leftSize, mid + 1, r, rs[rt]);
    }
}

int find(int x) {
    if (father[x] == x) return x;
    return father[x] = find(father[x]);
}

bool isSameSet(int x, int y) {
    return find(x) == find(y);
}

void unionSet(int x, int y) {
    int fx = find(x), fy = find(y);
    if (fx == fy) return;
    if (sz[fx] < sz[fy]) swap(fx, fy);
    father[fy] = fx;
    sz[fx] += sz[fy];
    root[fx] = mergeTree(1, n, root[fx], root[fy]);
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        int val;
        cin >> val;
        pos[val] = i;
        father[i] = i;
        sz[i] = 1;
        root[i] = add(val, 1, n, root[i]);
    }

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        if (!isSameSet(u, v)) unionSet(u, v);
    }

    cin >> q;
    while (q--) {
        char op;
        cin >> op;
        if (op == 'B') {
            int u, v;
            cin >> u >> v;
            if (!isSameSet(u, v)) unionSet(u, v);
        }
        else { 
            int x, k;
            cin >> x >> k;
            int rt = root[find(x)];
            int val = queryKth(k, 1, n, rt);
            if (val == -1) cout << -1 << '\n';
            else cout << pos[val] << '\n';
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

const int MAXN = 100005;
const int MAXV = 100000;
const int MAXT = MAXN * 50;
const int MAXP = 20;

int n, m;
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], tot;
int dep[MAXN], stjump[MAXN][MAXP];

int root[MAXN];
int ls[MAXT], rs[MAXT], maxCnt[MAXT], cntt;

int ans[MAXN];

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs(int u, int fa) {
    dep[u] = dep[fa] + 1;
    stjump[u][0] = fa;
    for (int p = 1; p < MAXP; ++p) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        dfs(v, u);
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

void pushUp(int i) {
    maxCnt[i] = max(maxCnt[ls[i]], maxCnt[rs[i]]);
}

int add(int pos, int delta, int l, int r, int i) {
    int rt = i;
    if (rt == 0) rt = ++cntt;
    if (l == r) {
        maxCnt[rt] += delta;
    } else {
        int mid = (l + r) >> 1;
        if (pos <= mid) {
            ls[rt] = add(pos, delta, l, mid, ls[rt]);
        } else {
            rs[rt] = add(pos, delta, mid + 1, r, rs[rt]);
        }
        pushUp(rt);
    }
    return rt;
}

int mergeTree(int l, int r, int a, int b) {
    if (a == 0 || b == 0) return a + b;
    if (l == r) {
        maxCnt[a] += maxCnt[b];
    } else {
        int mid = (l + r) >> 1;
        ls[a] = mergeTree(l, mid, ls[a], ls[b]);
        rs[a] = mergeTree(mid + 1, r, rs[a], rs[b]);
        pushUp(a);
    }
    return a;
}

int query(int l, int r, int i) {
    if (l == r) return l;
    int mid = (l + r) >> 1;
    if (maxCnt[ls[i]] >= maxCnt[rs[i]]) {
        return query(l, mid, ls[i]);
    } else {
        return query(mid + 1, r, rs[i]);
    }
}

void dfsCalc(int u, int fa) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        dfsCalc(v, u);
        root[u] = mergeTree(1, MAXV, root[u], root[v]);
    }
    if (maxCnt[root[u]] == 0) {
        ans[u] = 0;
    } else {
        ans[u] = query(1, MAXV, root[u]);
    }
}

void solve() {
    cin >> n >> m;
    for (int i = 1, u, v; i < n; ++i) {
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }

    dfs(1, 0);

    for (int i = 1; i <= m; ++i) {
        int x, y, v;
        cin >> x >> y >> v;
        int l = lca(x, y);
        int fa = stjump[l][0];
        root[x] = add(v, 1, 1, MAXV, root[x]);
        root[y] = add(v, 1, 1, MAXV, root[y]);
        root[l] = add(v, -1, 1, MAXV, root[l]);
        root[fa] = add(v, -1, 1, MAXV, root[fa]);
    }

    dfsCalc(1, 0);

    for (int i = 1; i <= n; ++i) {
        cout << ans[i] << endl;   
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
也可以树上启发式合并
const int MAXN = 300005;
const int MAXP = 20;
const int OFFSET = MAXN + 5;

int n, m;
int w[MAXN];

// 链式前向星
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], tot;

// 深度、父节点、子树大小、重儿子
int dep[MAXN], fa[MAXN], sz[MAXN], son[MAXN];
int stjump[MAXN][MAXP];

// 每个节点上的差分标记
vector<pair<int, int>> tagUp[MAXN];   // (值, 增量)
vector<pair<int, int>> tagDown[MAXN];

// 全局桶
int cntUp[MAXN * 2];     // 下标 [1, n]
int cntDown[MAXN * 2];   // 下标 [key + OFFSET]

int ans[MAXN];

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

// ---------- 预处理深度、倍增、轻重儿子 ----------
void dfs1(int u, int f) {
    dep[u] = dep[f] + 1;
    fa[u] = f;
    sz[u] = 1;
    son[u] = 0;
    int maxsz = 0;

    stjump[u][0] = f;
    for (int p = 1; p < MAXP; ++p)
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];

    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f) continue;
        dfs1(v, u);
        sz[u] += sz[v];
        if (sz[v] > maxsz) {
            maxsz = sz[v];
            son[u] = v;
        }
    }
}

// ---------- LCA ----------
int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    for (int p = MAXP - 1; p >= 0; --p) {
        if (dep[stjump[a][p]] >= dep[b])
            a = stjump[a][p];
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

// ---------- 添加/删除单个节点的标记 ----------
void addNode(int u, int delta) {
    for (auto &pr : tagUp[u]) {
        int val = pr.first;
        int d = pr.second * delta;
        cntUp[val] += d;
    }
    for (auto &pr : tagDown[u]) {
        int val = pr.first;
        int d = pr.second * delta;
        cntDown[val + OFFSET] += d;
    }
}

// ---------- 添加/删除整棵子树 ----------
void updateSubtree(int u, int delta) {
    addNode(u, delta);
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa[u]) continue;
        updateSubtree(v, delta);
    }
}

// ---------- DSU on tree ----------
void dfs2(int u, bool keep) {
    // 1. 轻儿子，清空
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa[u] || v == son[u]) continue;
        dfs2(v, false);
    }

    // 2. 重儿子，保留
    if (son[u]) dfs2(son[u], true);

    // 3. 加入 u 自身标记
    addNode(u, +1);

    // 4. 暴力加入轻儿子子树
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa[u] || v == son[u]) continue;
        updateSubtree(v, +1);
    }

    // 5. 查询答案
    int up = cntUp[dep[u] + w[u]];
    int down = cntDown[dep[u] - w[u] + OFFSET];
    ans[u] = up + down;

    // 6. 若为轻儿子，清空
    if (!keep) {
        updateSubtree(u, -1);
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
    for (int i = 1; i <= n; ++i) cin >> w[i];

    dfs1(1, 0);

    // 处理所有跑步者，差分标记
    for (int i = 1; i <= m; ++i) {
        int x, y;
        cin >> x >> y;
        int l = lca(x, y);
        int f = fa[l];

        // 向上路径
        tagUp[x].push_back({dep[x], +1});
        if (f) tagUp[f].push_back({dep[x], -1});

        // 向下路径
        int key = 2 * dep[l] - dep[x];
        tagDown[y].push_back({key, +1});
        tagDown[l].push_back({key, -1});
    }

    dfs2(1, true);

    for (int i = 1; i <= n; ++i) {
        cout << ans[i] << (i == n ? '\n' : ' ');
    }

    return 0;
}

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 300001;
const int MAXT = MAXN * 50;
const int MAXP = 20;

int n, m;
int w[MAXN];

int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], cntg;

int dep[MAXN], stjump[MAXN][MAXP];

int rtUp[MAXN], rtDown[MAXN];
int ls[MAXT], rs[MAXT], sum[MAXT], cntt;

int ans[MAXN];

void addEdge(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void dfs1(int u, int fa) {
    dep[u] = dep[fa] + 1;
    stjump[u][0] = fa;
    for (int p = 1; p < MAXP; ++p)
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != fa) dfs1(v, u);
    }
}

int getLca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    for (int p = MAXP - 1; p >= 0; --p)
        if (dep[stjump[a][p]] >= dep[b])
            a = stjump[a][p];
    if (a == b) return a;
    for (int p = MAXP - 1; p >= 0; --p)
        if (stjump[a][p] != stjump[b][p]) {
            a = stjump[a][p];
            b = stjump[b][p];
        }
    return stjump[a][0];
}

void pushUp(int i) {
    sum[i] = sum[ls[i]] + sum[rs[i]];
}

int add(int jobi, int jobv, int l, int r, int i) {
    int rt = i;
    if (rt == 0) rt = ++cntt;
    if (l == r) {
        sum[rt] += jobv;
    } else {
        int mid = (l + r) >> 1;
        if (jobi <= mid)
            ls[rt] = add(jobi, jobv, l, mid, ls[rt]);
        else
            rs[rt] = add(jobi, jobv, mid + 1, r, rs[rt]);
        pushUp(rt);
    }
    return rt;
}

int mergeTree(int l, int r, int a, int b) {
    if (a == 0 || b == 0) return a + b;
    if (l == r) {
        sum[a] += sum[b];
    } else {
        int mid = (l + r) >> 1;
        ls[a] = mergeTree(l, mid, ls[a], ls[b]);
        rs[a] = mergeTree(mid + 1, r, rs[a], rs[b]);
        pushUp(a);
    }
    return a;
}

int query(int jobi, int l, int r, int i) {
    if (jobi < l || jobi > r || i == 0) return 0;
    if (l == r) return sum[i];
    int mid = (l + r) >> 1;
    if (jobi <= mid)
        return query(jobi, l, mid, ls[i]);
    else
        return query(jobi, mid + 1, r, rs[i]);
}

void calc(int u, int fa) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != fa) {
            calc(v, u);
            rtUp[u] = mergeTree(1, n, rtUp[u], rtUp[v]);
            rtDown[u] = mergeTree(-n, n, rtDown[u], rtDown[v]);
        }
    }
    ans[u] = query(dep[u] + w[u], 1, n, rtUp[u])
           + query(dep[u] - w[u], -n, n, rtDown[u]);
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
    for (int i = 1; i <= n; ++i) cin >> w[i];

    dfs1(1, 0);

    for (int i = 1; i <= m; ++i) {
        int x, y;
        cin >> x >> y;
        int lca = getLca(x, y);
        int lcafa = stjump[lca][0];

        rtUp[x] = add(dep[x], 1, 1, n, rtUp[x]);
        rtUp[lcafa] = add(dep[x], -1, 1, n, rtUp[lcafa]);

        int key = 2 * dep[lca] - dep[x];
        rtDown[y] = add(key, 1, -n, n, rtDown[y]);
        rtDown[lca] = add(key, -1, -n, n, rtDown[lca]);
    }

    calc(1, 0);

    for (int i = 1; i <= n; ++i) {
        cout << ans[i] << (i == n ? '\n' : ' ');
    }

    return 0;
}
线段树合并

