// 一共有n个节点，给定n-1条边，每条边有边权，所有节点组成一棵树
// 一共有m条查询，每条查询给定数字k，打印树上距离为k的点对是否存在
const int MAXN = 10005;
const int MAXM = 105;
const int MAXV = 10000005;
int query[MAXM];
int maxk;
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], weight[MAXN << 1], cntg;
bool vis[MAXN];
int siz[MAXN];
int cur[MAXN], cntc;
int all[MAXN], cnta;
bool exist[MAXV];
bool ans[MAXM];
void addEdge(int u, int v, int w) {
    to[++cntg] = v;
    weight[cntg] = w;
    nxt[cntg] = head[u];
    head[u] = cntg;
}
void getSize(int u, int f) {
    siz[u] = 1;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f || vis[v]) continue;
        getSize(v, u);
        siz[u] += siz[v];
int getCentroid(int u, int f) {
    getSize(u, f);
    int half = siz[u] >> 1;
    bool find = false;
    while (!find) {
        find = true;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == f || vis[v] || siz[v] <= half) continue;
            f = u;
            u = v;
            find = false;
            break;
        }
    }
    return u;
void dfs(int u, int f, int dis) {
    if (dis > maxk) return;
    cur[++cntc] = dis;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f || vis[v]) continue;
        dfs(v, u, dis + weight[e]);
    }
}
void calc(int u) {
    cnta = 0;
    exist[0] = true;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v]) continue;
        cntc = 0;
        dfs(v, u, weight[e]);
        for (int i = 1; i <= m; ++i) {
            for (int j = 1; !ans[i] && j <= cntc; ++j) {
                if (query[i] - cur[j] >= 0) {
                    ans[i] = ans[i] || exist[query[i] - cur[j]];
                }
            }
        }
        for (int i = 1; i <= cntc; ++i) {
            all[++cnta] = cur[i];
            exist[cur[i]] = true;
        }
    }
    for (int i = 1; i <= cnta; ++i) {
        exist[all[i]] = false;
    }
}
void divide(int u) {
    vis[u] = true;
    calc(u);
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v]) continue;
        divide(getCentroid(v, u));
void solve() {
    cin >> n >> m;
    for (int i = 1; i < n; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        addEdge(u, v, w);
        addEdge(v, u, w);
    }
    for (int i = 1; i <= m; ++i) {
        cin >> query[i];
        maxk = max(maxk, query[i]);
    }
    divide(getCentroid(1, 0))

// 一共有n个节点，给定n-1条边，每条边有边权，所有节点组成一棵树
// 给定数字k，求出树上两点距离<=k的点对数量
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], weight[MAXN << 1], cntg;
bool vis[MAXN];
int siz[MAXN];
int disArr[MAXN], cnta;
void addEdge(int u, int v, int w) {
    to[++cntg] = v;
    weight[cntg] = w;
    nxt[cntg] = head[u];
    head[u] = cntg;
}
void getSize(int u, int f) {
    siz[u] = 1;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f || vis[v]) continue;
        getSize(v, u);
        siz[u] += siz[v];
    }
}
int getCentroid(int u, int f) {
    getSize(u, f);
    int half = siz[u] >> 1;
    bool find = false;
    while (!find) {
        find = true;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == f || vis[v] || siz[v] <= half) continue;
            f = u;
            u = v;
            find = false;
            break;
        }
    }
    return u;
void dfs(int u, int f, int dis) {
    if (dis > k) return;
    disArr[++cnta] = dis;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f || vis[v]) continue;
        dfs(v, u, dis + weight[e]);
    }
}
i64 calc(int u, int dis) {
    cnta = 0;
    dfs(u, 0, dis);
    i64 ans = 0;
    sort(disArr + 1, disArr + cnta + 1);
    for (int l = 1, r = cnta; l <= r;) {
        if (disArr[l] + disArr[r] <= k) {
            ans += r - l;
            ++l;
        } else {
            --r;
        }
    }
    return ans;
}
i64 divide(int u) {
    vis[u] = true;
    i64 ans = calc(u, 0);
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v]) continue;
        ans -= calc(v, weight[e]);
        ans += divide(getCentroid(v, u));
    }
    return ans;

// 一共有n个节点，所有节点组成一棵树，1号节点是树头
// 从2号点开始，给定每个点的父节点编号、与父节点之间无向边的边权
// 给定两个整数limitl、limitw，要求两点之间的简单路径满足如下关系
// 路径权值和 <= limitw、路径边数 <= limitl，求出这样的点对数量
// 本题规定(x, x)不是点对，(x, y)和(y, x)认为是同一个点对
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;

struct Node {
    int dis, edge;
};

bool cmpNode(const Node &a, const Node &b) {
    return a.dis < b.dis;
}

int n, limitl, limitw;
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], weight[MAXN << 1], cntg;
bool vis[MAXN];
int siz[MAXN];
Node arr[MAXN];
int cnta;
int tree[MAXN];
void addEdge(int u, int v, int w) {
    to[++cntg] = v;
    weight[cntg] = w;
    nxt[cntg] = head[u];
    head[u] = cntg;
}
int lowbit(int i) {
    return i & -i;
}
void add(int i, int v) {
    ++i;
    while (i <= limitl + 1) {
        tree[i] += v;
        i += lowbit(i);
    }
}
int querySum(int i) {
    ++i;
    int res = 0;
    while (i > 0) {
        res += tree[i];
        i -= lowbit(i);
    }
    return res;
}
void getSize(int u, int f) {
    siz[u] = 1;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f || vis[v]) continue;
        getSize(v, u);
        siz[u] += siz[v];
    }
}
int getCentroid(int u, int f) {
    getSize(u, f);
    int half = siz[u] >> 1;
    bool find = false;
    while (!find) {
        find = true;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == f || vis[v] || siz[v] <= half) continue;
            f = u;
            u = v;
            find = false;
            break;
        }
    }
    return u;
}
void dfs(int u, int f, int dis, int edge) {
    if (dis > limitw || edge > limitl) return;
    arr[++cnta] = {dis, edge};
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f || vis[v]) continue;
        dfs(v, u, dis + weight[e], edge + 1);
    }
}
i64 calc(int u, int dis, int edge) {
    cnta = 0;
    dfs(u, 0, dis, edge);
    sort(arr + 1, arr + cnta + 1, cmpNode);
    for (int i = 1; i <= cnta; ++i) {
        add(arr[i].edge, 1);
    }
    i64 ans = 0;
    for (int l = 1, r = cnta; l <= r; ) {
        if (arr[l].dis + arr[r].dis <= limitw) {
            add(arr[l].edge, -1);
            ans += querySum(limitl - arr[l].edge);
            ++l;
        } else {
            add(arr[r].edge, -1);
            --r;
        }
    }
    return ans;
}
i64 divide(int u) {
    vis[u] = true;
    i64 ans = calc(u, 0, 0);
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v]) continue;
        ans -= calc(v, weight[e], 1);
        ans += divide(getCentroid(v, u));
    }
    return ans;
}
void solve() {
    cin >> n >> limitl >> limitw;
    for (int i = 2; i <= n; ++i) {
        int fa, w;
        cin >> fa >> w;
        addEdge(i, fa, w);
        addEdge(fa, i, w);
    }
    cout << divide(getCentroid(1, 0)) << endl;
}

// 一共有n个节点，给定n-1条边，所有节点组成一棵树
// 给定长度为n的数组color，color[i]表示i号节点的颜色，颜色有k种
// 你需要在树上找到一个连通区，连通区内出现的每种颜色，在连通区外不存在int color[MAXN];
int headg[MAXN], tog[MAXN << 1], nextg[MAXN << 1], cntg;
int headc[MAXN], toc[MAXN], nextc[MAXN], cntc;
bool vis[MAXN];
int siz[MAXN];
int father[MAXN];
int nodeRoot[MAXN];
bool nodeVis[MAXN];
bool colorVis[MAXN];
void addEdge(int u, int v) {
    tog[++cntg] = v;
    nextg[cntg] = headg[u];
    headg[u] = cntg;
}
void addNode(int c, int u) {
    toc[++cntc] = u;
    nextc[cntc] = headc[c];
    headc[c] = cntc;
}
void getSize(int u, int f) {
    siz[u] = 1;
    for (int e = headg[u]; e; e = nextg[e]) {
        int v = tog[e];
        if (v == f || vis[v]) continue;
        getSize(v, u);
        siz[u] += siz[v];
    }
}
int getCentroid(int u, int f) {
    getSize(u, f);
    int half = siz[u] >> 1;
    bool find = false;
    while (!find) {
        find = true;
        for (int e = headg[u]; e; e = nextg[e]) {
            int v = tog[e];
            if (v == f || vis[v] || siz[v] <= half) continue;
            f = u;
            u = v;
            find = false;
            break;
        }
    }
    return u;
}
void dfs(int u, int f, int root) {
    father[u] = f;
    nodeRoot[u] = root;
    nodeVis[u] = false;
    colorVis[color[u]] = false;
    for (int e = headg[u]; e; e = nextg[e]) {
        int v = tog[e];
        if (v == f || vis[v]) continue;
        dfs(v, u, root);
    }
}
int calc(int u) {
    dfs(u, 0, u);
    queue<int> q;
    q.push(u);
    nodeVis[u] = true;
    int ans = 0;
    while (!q.empty()) {
        int cur = q.front();
        q.pop();
        if (cur != u && !nodeVis[father[cur]]) {
            q.push(father[cur]);
            nodeVis[father[cur]] = true;
        }
        if (!colorVis[color[cur]]) {
            colorVis[color[cur]] = true;
            ++ans;
            for (int e = headc[color[cur]]; e; e = nextc[e]) {
                int v = toc[e];
                if (nodeRoot[v] != u) {
                    return INF;
                }
                if (!nodeVis[v]) {
                    q.push(v);
                    nodeVis[v] = true;
                }
            }
        }
    }
    return ans;
}
int divide(int u) {
    vis[u] = true;
    int ans = calc(u);
    for (int e = headg[u]; e; e = nextg[e]) {
        int v = tog[e];
        if (vis[v]) continue;
        ans = min(ans, divide(getCentroid(v, u)));
    }
    return ans;
}

// 一共有n个商店，有n-1条路构成一棵树，第i个商店只卖第i种物品
// 给定每种物品三个属性，价值v[i]、单价c[i]、数量d[i]
// 你逛商店可能会购买物品，要求所有买过东西的商店，在树上必须连通
int t, n, m;
int v[MAXN], c[MAXN], d[MAXN];
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], cntg;
bool vis[MAXN];
int siz[MAXN];
int nodeArr[MAXN], endDfn[MAXN], cntd;
int val[MAXN], cost[MAXN];
int dp[MAXN + 1][MAXM];
void addEdge(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = head[u];
    head[u] = cntg;
}
void prepare() {
    cntg = 0;
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        vis[i] = false;
    }
}
void getSize(int u, int f) {
    siz[u] = 1;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f || vis[v]) continue;
        getSize(v, u);
        siz[u] += siz[v];
    }
}
int getCentroid(int u, int f) {
    getSize(u, f);
    int half = siz[u] >> 1;
    bool find = false;
    while (!find) {
        find = true;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == f || vis[v] || siz[v] <= half) continue;
            f = u;
            u = v;
            find = false;
            break;
        }
    }
    return u;
void dfs(int u, int f) {
    nodeArr[++cntd] = u;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f || vis[v]) continue;
        dfs(v, u);
    }
    endDfn[u] = cntd;
}
int calc(int u) {
    cntd = 0;
    dfs(u, 0);
    for (int i = cntd; i > 0; --i) {
        int cur = nodeArr[i];
        int cnt = d[cur] - 1;
        int num = 0;
        for (int k = 1; k <= cnt; k <<= 1) {
            val[++num] = v[cur] * k;
            cost[num] = c[cur] * k;
            cnt -= k;
        }
        if (cnt > 0) {
            val[++num] = v[cur] * cnt;
            cost[num] = c[cur] * cnt;
        }
        for (int j = m; j >= c[cur]; --j) {
            dp[i][j] = dp[i + 1][j - c[cur]] + v[cur];
        }
        for (int k = 1; k <= num; ++k) {
            for (int j = m; j >= cost[k]; --j) {
                dp[i][j] = max(dp[i][j], dp[i][j - cost[k]] + val[k]);
            }
        }
        for (int j = 0; j <= m; ++j) {
            dp[i][j] = max(dp[i][j], dp[endDfn[cur] + 1][j]);
        }
    }
    int ans = dp[1][m];
    for (int i = 1; i <= cntd; ++i) {
        for (int j = 0; j <= m; ++j) {
            dp[i][j] = 0;
        }
    }
    return ans;
}
int divide(int u) {
    vis[u] = true;
    int ans = calc(u);
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v]) continue;
        ans = max(ans, divide(getCentroid(v, u)));
    }
    return ans;
}

// 一共有n个节点，给定n-1条边，每条边给定边权，所有节点组成一棵树
// 一条简单路径上，收集所有边权组成序列，其中的 下中位数 作为路径的权
// 边数在[limitl, limitr]范围的所有路径中，找到最大权的路径
// 如果有多条路径，找到其中一个方案即可，打印两个端点
int n, L, R, curX;
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], ew[MAXN << 1], cntg;
int wt[MAXN], wc;
bool vis[MAXN];
int siz[MAXN];
int maxv[MAXN << 2], maxid[MAXN << 2];
int mx[MAXN];
int dep[MAXN], ds[MAXN], nodeArr[MAXN], cntd;
int best, bid;
int ansA, ansB;
void addEdge(int u, int v, int w) {
    to[++cntg] = v;
    ew[cntg] = w;
    nxt[cntg] = head[u];
    head[u] = cntg;
}
void getSize(int u, int f) {
    siz[u] = 1;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f || vis[v]) continue;
        getSize(v, u);
        siz[u] += siz[v];
    }
}
int getCentroid(int u, int f) {
    getSize(u, f);
    int half = siz[u] >> 1;
    bool find = false;
    while (!find) {
        find = true;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == f || vis[v] || siz[v] <= half) continue;
            f = u;
            u = v;
            find = false;
            break;
        }
    }
    return u;
}
void update(int o, int l, int r, int p, int v, int id) {
    if (l == r) { maxv[o] = v; maxid[o] = id; return; }
    int mid = (l + r) >> 1;
    if (p <= mid) update(o << 1, l, mid, p, v, id);
    else update(o << 1 | 1, mid + 1, r, p, v, id);
    if (maxv[o << 1] >= maxv[o << 1 | 1]) { maxv[o] = maxv[o << 1]; maxid[o] = maxid[o << 1]; }
    else { maxv[o] = maxv[o << 1 | 1]; maxid[o] = maxid[o << 1 | 1]; }
}
void query(int o, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        if (maxv[o] > best) { best = maxv[o]; bid = maxid[o]; }
        return;
    }
    int mid = (l + r) >> 1;
    if (ql <= mid) query(o << 1, l, mid, ql, qr);
    if (qr > mid) query(o << 1 | 1, mid + 1, r, ql, qr);
}
void dfs(int u, int f, int d, int s) {
    dep[u] = d; ds[u] = s; nodeArr[++cntd] = u;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f || vis[v]) continue;
        dfs(v, u, d + 1, s + (ew[e] >= curX ? 1 : -1));
    }
}
bool calc(int u) {
    int mxDep = 0;
    update(1, 0, n, 0, 0, u);
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v]) continue;
        cntd = 0;
        dfs(v, u, 1, (ew[e] >= curX ? 1 : -1));
        for (int i = 1; i <= cntd; ++i) {
            int x = nodeArr[i], d = dep[x], s = ds[x];
            int l = max(0, L - d), r = min(mxDep, R - d);
            if (l <= r) {
                best = NEG; bid = 0;
                query(1, 0, n, l, r);
                if (s + best > 0) { ansA = x; ansB = bid; return true; }
            }
        }
        for (int i = 1; i <= cntd; ++i) {
            int x = nodeArr[i], d = dep[x], s = ds[x];
            if (s > mx[d]) { mx[d] = s; update(1, 0, n, d, s, x); if (d > mxDep) mxDep = d; }
        }
    }
    for (int d = 0; d <= mxDep; ++d) { mx[d] = NEG; update(1, 0, n, d, NEG, 0); }
    return false;
}
bool divide(int u) {
    vis[u] = true;
    if (calc(u)) return true;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v]) continue;
        if (divide(getCentroid(v, u))) return true;
    }
    return false;
}
bool check(int x) {
    curX = x;
    memset(vis, 0, sizeof(vis));
    for (int d = 0; d <= n; ++d) { mx[d] = NEG; update(1, 0, n, d, NEG, 0); }
    return divide(getCentroid(1, 0));
}
void solve() {
    cin >> n >> L >> R;
    for (int i = 1; i < n; ++i) {
        int u, v, w; cin >> u >> v >> w;
        addEdge(u, v, w); addEdge(v, u, w);
        wt[++wc] = w;
    }
    sort(wt + 1, wt + wc + 1);
    int m = unique(wt + 1, wt + wc + 1) - (wt + 1);
    int lo = 1, hi = m;
    while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        if (check(wt[mid])) lo = mid + 1;
        else hi = mid - 1;
    }
    cout << ansA << " " << ansB << "\n";

// 一共有n个节点，给定n-1条边，每条边给定边权，所有节点组成一棵树
// 节点i到节点j的简单路径，边权的累加和，定义为dist(i, j)
// 编号区间[x, y]，考虑所有点对(a, b)，要求 x <= a < b <= y
// 如果dist(a, b)是所有情况中最小的，则称(a, b)为区间[x, y]的支配点对
// 也可以说，区间[x, y]的支配点对距离为dist(a, b)
// 特别的，如果x == y，那么不存在满足要求的点对，此时支配点对距离为-1
// 一共有m次查询，格式 x y : 保证x <= y，打印[x, y]的支配点对距离
// 1 <= n <= 2 * 10^5    1 <= m <= 10^6    1 <= 边权 <= 10^9
int qx[MAXM], qy[MAXM], qid[MAXM];
int pa[MAXP], pb[MAXP];
i64 pdist[MAXP];
int cntp;
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], weight[MAXN << 1], cntg;
bool vis[MAXN];
int siz[MAXN];
i64 dist_[MAXN];
int nodeArr[MAXN], cnta;
int sta[MAXN], top;
i64 minTree[MAXN << 2];
i64 ans[MAXM];
void addEdge(int u, int v, int w) {
    to[++cntg] = v;
    weight[cntg] = w;
    nxt[cntg] = head[u];
    head[u] = cntg;
}
void getSize(int u, int f) {
    siz[u] = 1;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f || vis[v]) continue;
        getSize(v, u);
        siz[u] += siz[v];
    }
}
int getCentroid(int u, int f) {
    getSize(u, f);
    int half = siz[u] >> 1;
    bool find = false;
    while (!find) {
        find = true;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == f || vis[v] || siz[v] <= half) continue;
            f = u;
            u = v;
            find = false;
            break;
        }
    }
    return u;
}
void dfs(int u, int f, i64 d) {
    dist_[u] = d;
    nodeArr[++cnta] = u;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        int w = weight[e];
        if (v == f || vis[v]) continue;
        dfs(v, u, d + w);
    }
}
void stackAdd(int cur) {
    while (top > 0 && dist_[sta[top]] >= dist_[cur]) {
        pa[++cntp] = min(sta[top], cur);
        pb[cntp] = max(sta[top], cur);
        pdist[cntp] = dist_[sta[top]] + dist_[cur];
        --top;
    }
    sta[++top] = cur;
}
void calc(int u) {
    cnta = 0;
    dfs(u, 0, 0);
    sort(nodeArr + 1, nodeArr + cnta + 1);
    top = 0;
    for (int i = 1; i <= cnta; ++i) {
        stackAdd(nodeArr[i]);
    }
    top = 0;
    for (int i = cnta; i >= 1; --i) {
        stackAdd(nodeArr[i]);
    }
}
void divide(int u) {
    vis[u] = true;
    calc(u);
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v]) continue;
        divide(getCentroid(v, u));
    }
}
bool cmpQuery(int a, int b) {
    return qy[a] < qy[b];
}
bool cmpPair(int a, int b) {
    return pb[a] < pb[b];
}
void up(int i) {
    minTree[i] = min(minTree[i << 1], minTree[i << 1 | 1]);
}
void build(int l, int r, int i) {
    if (l == r) {
        minTree[i] = INF;
    } else {
        int mid = (l + r) >> 1;
        build(l, mid, i << 1);
        build(mid + 1, r, i << 1 | 1);
        up(i);
    }
}
void update(int jobi, i64 jobv, int l, int r, int i) {
    if (l == r) {
        minTree[i] = min(minTree[i], jobv);
    } else {
        int mid = (l + r) >> 1;
        if (jobi <= mid) {
            update(jobi, jobv, l, mid, i << 1);
        } else {
            update(jobi, jobv, mid + 1, r, i << 1 | 1);
        }
        up(i);
    }
}
i64 query(int jobl, int jobr, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        return minTree[i];
    }
    i64 res = INF;
    int mid = (l + r) >> 1;
    if (jobl <= mid) {
        res = min(res, query(jobl, jobr, l, mid, i << 1));
    }
    if (jobr > mid) {
        res = min(res, query(jobl, jobr, mid + 1, r, i << 1 | 1));
    }
    return res;
}
void compute() {
    divide(getCentroid(1, 0));
    int qord[MAXM], pord[MAXP];
    for (int i = 1; i <= m; ++i) qord[i] = i;
    sort(qord + 1, qord + m + 1, cmpQuery);
    for (int i = 1; i <= cntp; ++i) pord[i] = i;
    sort(pord + 1, pord + cntp + 1, cmpPair);
    build(1, n, 1);
    int j = 1;
    for (int ii = 1; ii <= m; ++ii) {
        int qi = qord[ii];
        for (; j <= cntp && pb[pord[j]] <= qy[qi]; ++j) {
            int pi = pord[j];
            update(pa[pi], pdist[pi], 1, n, 1);
        }
        if (qx[qi] == qy[qi]) {
            ans[qid[qi]] = -1;
        } else {
            ans[qid[qi]] = query(qx[qi], qy[qi], 1, n, 1);
