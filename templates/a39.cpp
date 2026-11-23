// 图里有n个点，m条无向边，边的编号1~m，没有边权，所有点都连通
// 一共有q条查询，查询的格式如下
// 查询 x y z : 从两个点x和y出发，希望经过的点数量等于z
//              每个点可以重复经过，但是重复经过只计算一次
//              经过边的最大编号，最小是多少
const int MAXK = 200005;
const int MAXM = 100005;
const int MAXP = 20;
int edge[MAXM][3];
int father[MAXK];
int head[MAXK], to[MAXK], nxt[MAXK], cntg;
int nodeKey[MAXK], cntu;
int leafsiz[MAXK];
int stjump[MAXK][MAXP];
void addEdge(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = head[u];
    head[u] = cntg;
}
int find(int i) {
    if (i != father[i]) {
        father[i] = find(father[i]);
    }
    return father[i];
}
bool cmpEdge(const int a[], const int b[]) {
    return a[2] < b[2];
}
void kruskalRebuild() {
    for (int i = 1; i <= n; ++i) {
        father[i] = i;
    }
    sort(edge + 1, edge + m + 1, cmpEdge);
    cntu = n;
    for (int i = 1; i <= m; ++i) {
        int fx = find(edge[i][0]);
        int fy = find(edge[i][1]);
        if (fx != fy) {
            father[fx] = father[fy] = ++cntu;
            father[cntu] = cntu;
            nodeKey[cntu] = edge[i][2];
            addEdge(cntu, fx);
            addEdge(cntu, fy);
        }
    }
}
void dfs(int u, int f) {
    stjump[u][0] = f;
    for (int p = 1; p < MAXP; ++p) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = head[u]; e; e = nxt[e]) {
        dfs(to[e], u);
    }
    if (u <= n) {
        leafsiz[u] = 1;
    } else {
        leafsiz[u] = 0;
    }
    for (int e = head[u]; e; e = nxt[e]) {
        leafsiz[u] += leafsiz[to[e]];
    }
}
bool check(int x, int y, int z, int limit) {
    for (int p = MAXP - 1; p >= 0; --p) {
        if (stjump[x][p] > 0 && nodeKey[stjump[x][p]] <= limit) {
            x = stjump[x][p];
        }
    }
    for (int p = MAXP - 1; p >= 0; --p) {
        if (stjump[y][p] > 0 && nodeKey[stjump[y][p]] <= limit) {
            y = stjump[y][p];
        }
    }
    if (x == y) {
        return leafsiz[x] >= z;
    }
    return leafsiz[x] + leafsiz[y] >= z;
}
int query(int x, int y, int z) {
    int l = 1, r = m, mid, ans = 0;
    while (l <= r) {
        mid = (l + r) >> 1;
        if (check(x, y, z, mid)) {
            ans = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    return ans;
}

// 一共有n个点，m条无向边，原图连通，每条边有长度l和海拔a
// 一共有q条查询，格式如下
// 查询 x y : 起初走过海拔 > y的边免费，可视为开车，但是车不能走海拔 <= y的边
//            你可以在任意节点下车，车不能再用
//            下车后经过每条边的长度(包括海拔 > y 的边)，都算入步行长度
//            你想从点x到1号点，打印最小步行长度
struct Edge {
    int u, v, l, a;
};
bool cmpEdge(const Edge &x, const Edge &y) {
    return x.a > y.a;
}
struct HeapNode {
    int cur, dis;
};
struct HeapNodeCmp {
    bool operator()(const HeapNode &x, const HeapNode &y) const {
        return x.dis > y.dis;
    }
};
int n, m, q, k, s;
Edge edge[MAXM];
int headg[MAXN], tog[MAXM << 1], weightg[MAXM << 1], nxtg[MAXM << 1], cntg;
int dist_[MAXN];
bool vis[MAXN];
priority_queue<HeapNode, vector<HeapNode>, HeapNodeCmp> heap;
int father[MAXK];
int headk[MAXK], tok[MAXK], nxtk[MAXK], cntk;
int nodeKey[MAXK], cntu;
int mindist[MAXK];
int stjump[MAXK][MAXP];
void clear() {
    cntg = 0;
    cntk = 0;
    for (int i = 1; i <= n; ++i) {
        headg[i] = 0;
    }
    for (int i = 1; i <= 2 * n; ++i) {
        headk[i] = 0;
    }
}
void addEdgeG(int u, int v, int w) {
    tog[++cntg] = v;
    weightg[cntg] = w;
    nxtg[cntg] = headg[u];
    headg[u] = cntg;
}
void dijkstra() {
    for (int i = 1; i <= m; ++i) {
        addEdgeG(edge[i].u, edge[i].v, edge[i].l);
        addEdgeG(edge[i].v, edge[i].u, edge[i].l);
    }
    for (int i = 1; i <= n; ++i) {
        dist_[i] = INF;
        vis[i] = false;
    }
    dist_[1] = 0;
    heap.push({1, 0});
    while (!heap.empty()) {
        HeapNode node = heap.top();
        heap.pop();
        int x = node.cur;
        int v = node.dis;
        if (vis[x]) continue;
        vis[x] = true;
        for (int e = headg[x]; e; e = nxtg[e]) {
            int y = tog[e];
            int w = weightg[e];
            if (!vis[y] && dist_[y] > v + w) {
                dist_[y] = v + w;
                heap.push({y, dist_[y]});
void addEdgeK(int u, int v) {
    tok[++cntk] = v;
    nxtk[cntk] = headk[u];
    headk[u] = cntk;
}
int find(int i) {
    if (father[i] != i) {
        father[i] = find(father[i]);
    }
    return father[i];
}
void kruskalRebuild() {
    for (int i = 1; i <= n; ++i) {
        father[i] = i;
    }
    sort(edge + 1, edge + m + 1, cmpEdge);
    cntu = n;
    for (int i = 1; i <= m; ++i) {
        int fx = find(edge[i].u);
        int fy = find(edge[i].v);
        if (fx != fy) {
            ++cntu;
            father[fx] = cntu;
            father[fy] = cntu;
            father[cntu] = cntu;
            nodeKey[cntu] = edge[i].a;
            addEdgeK(cntu, fx);
            addEdgeK(cntu, fy);
        }
    }
}
void dfs(int u, int f) {
    stjump[u][0] = f;
    for (int p = 1; p < MAXP; ++p) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = headk[u]; e; e = nxtk[e]) {
        dfs(tok[e], u);
    }
    if (u <= n) {
        mindist[u] = dist_[u];
    } else {
        mindist[u] = INF;
    }
    for (int e = headk[u]; e; e = nxtk[e]) {
        mindist[u] = min(mindist[u], mindist[tok[e]]);
    }
}
int query(int node, int line) {
    for (int p = MAXP - 1; p >= 0; --p) {
        if (stjump[node][p] > 0 && nodeKey[stjump[node][p]] > line) {
            node = stjump[node][p];
        }
    }
    return mindist[node];
}
void solve() {
    cin >> n >> m;
    clear();
    for (int i = 1; i <= m; ++i) {
        cin >> edge[i].u >> edge[i].v >> edge[i].l >> edge[i].a;
    }
    dijkstra();
    kruskalRebuild();
    dfs(cntu, 0);
}
