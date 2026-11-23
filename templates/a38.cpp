// 一共有n个节点，给定n-1条无向边，所有节点组成一棵树
// 如果在节点a和节点b之间建立新通道，那么代价是两个节点在树上的距离
// 一共有q条查询，每条查询格式如下
// 查询 k a1 a2 ... ak : 给出了k个不同的节点，任意两个节点之间都会建立新通道
//                       打印新通道的代价和、新通道中代价最小的值、新通道中代价最大的值
const int MAXN = 1000005;
const int MAXP = 20;
const i64 INF = 1LL << 60;
int n, q, k;
int headg[MAXN], to[MAXN << 1], nxt[MAXN << 1], cntg;
int headv[MAXN], tov[MAXN], nxtv[MAXN], cntv;
int dep[MAXN], dfn[MAXN], stjump[MAXN][MAXP], cntd;
int arr[MAXN];
bool isKey[MAXN];
int tmp[MAXN << 1];
int siz[MAXN];
i64 sum[MAXN];
i64 nearv[MAXN];
i64 farv[MAXN];
i64 costSum, costMin, costMax;
void addEdgeG(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = headg[u];
    headg[u] = cntg;
}
void addEdgeV(int u, int v) {
    tov[++cntv] = v;
    nxtv[cntv] = headv[u];
    headv[u] = cntv;
}
bool cmpDfn(int a, int b) {
    return dfn[a] < dfn[b];
}
void dfs(int u, int f) {
    dep[u] = dep[f] + 1;
    dfn[u] = ++cntd;
    stjump[u][0] = f;
    for (int p = 1; p < MAXP; ++p) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = headg[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f) continue;
        dfs(v, u);
int getLca(int a, int b) {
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
int buildVirtualTree() {
    sort(arr + 1, arr + k + 1, cmpDfn);
    int len = 0;
    for (int i = 1; i < k; ++i) {
        tmp[++len] = arr[i];
        tmp[++len] = getLca(arr[i], arr[i + 1]);
    }
    tmp[++len] = arr[k];
    sort(tmp + 1, tmp + len + 1, cmpDfn);
    len = unique(tmp + 1, tmp + len + 1) - tmp - 1;
    cntv = 0;
    for (int i = 1; i <= len; ++i) {
        headv[tmp[i]] = 0;
    }
    for (int i = 1; i < len; ++i) {
        addEdgeV(getLca(tmp[i], tmp[i + 1]), tmp[i + 1]);
    }
    return tmp[1];
}
void dp(int u) {
    siz[u] = isKey[u] ? 1 : 0;
    sum[u] = 0;
    if (isKey[u]) {
        farv[u] = nearv[u] = 0;
    } else {
        nearv[u] = INF;
        farv[u] = -INF;
    }
    for (int e = headv[u]; e; e = nxtv[e]) {
        int v = tov[e];
        dp(v);
        i64 len = dep[v] - dep[u];
        costSum += (sum[u] + 1LL * siz[u] * len) * siz[v] + sum[v] * siz[u];
        siz[u] += siz[v];
        sum[u] += sum[v] + len * siz[v];
        costMin = min(costMin, nearv[u] + nearv[v] + len);
        costMax = max(costMax, farv[u] + farv[v] + len);
        nearv[u] = min(nearv[u], nearv[v] + len);
        farv[u] = max(farv[u], farv[v] + len);
    }
}
void compute() {
    for (int i = 1; i <= k; ++i) {
        isKey[arr[i]] = true;
    }
    int tree = buildVirtualTree();
    costSum = 0;
    costMin = INF;
    costMax = -INF;
    dp(tree);
    for (int i = 1; i <= k; ++i) {
        isKey[arr[i]] = false;
    }
}
void solve() {
    cin >> n;
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        addEdgeG(u, v);
        addEdgeG(v, u);
    }
    dfs(1, 0);
    cin >> q;
    for (int t = 1; t <= q; ++t) {
        cin >> k;
        for (int i = 1; i <= k; ++i) {
            cin >> arr[i];
        }
        compute();
        cout << costSum << " " << costMin << " " << costMax << endl;
    }
}

// 一共有n个节点，给定n-1条无向边，所有节点组成一棵树
// 一共有q条查询，每条查询格式如下
// 查询 k a1 a2 ... ak : 给出了k个不同的管理点，树上每个点都找最近的管理点来管理自己
//                       如果某个节点的最近管理点有多个，选择编号最小的管理点
//                       打印每个管理点，管理的节点数量
int headg[MAXN], to[MAXN << 1], nxt[MAXN << 1], cntg;
int headv[MAXN], tov[MAXN], nxtv[MAXN], cntv;
int dep[MAXN], siz[MAXN], dfn[MAXN], stjump[MAXN][MAXP], cntd;
int order[MAXN], arr[MAXN];
bool isKey[MAXN];
int tmp[MAXN << 1];
int manager[MAXN], dist_[MAXN], ans[MAXN];
void addEdgeG(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = headg[u];
    headg[u] = cntg;
}
void addEdgeV(int u, int v) {
    tov[++cntv] = v;
    nxtv[cntv] = headv[u];
    headv[u] = cntv;
}
bool cmpDfn(int a, int b) {
    return dfn[a] < dfn[b];
}
void dfs(int u, int f) {
    dep[u] = dep[f] + 1;
    siz[u] = 1;
    dfn[u] = ++cntd;
    stjump[u][0] = f;
    for (int p = 1; p < MAXP; ++p) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = headg[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f) continue;
        dfs(v, u);
        siz[u] += siz[v];
    }
}
int getLca(int a, int b) {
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
int buildVirtualTree() {
    sort(arr + 1, arr + k + 1, cmpDfn);
    int len = 0;
    tmp[++len] = 1;
    for (int i = 1; i < k; ++i) {
        tmp[++len] = arr[i];
        tmp[++len] = getLca(arr[i], arr[i + 1]);
    }
    tmp[++len] = arr[k];
    sort(tmp + 1, tmp + len + 1, cmpDfn);
    len = unique(tmp + 1, tmp + len + 1) - tmp - 1;
    cntv = 0;
    for (int i = 1; i <= len; ++i) {
        headv[tmp[i]] = 0;
    }
    for (int i = 1; i < len; ++i) {
        addEdgeV(getLca(tmp[i], tmp[i + 1]), tmp[i + 1]);
    }
    return tmp[1];
}
void dp1(int u) {
    dist_[u] = 1000000001;
    for (int e = headv[u]; e; e = nxtv[e]) {
        int v = tov[e];
        dp1(v);
        int w = dep[v] - dep[u];
        if (dist_[v] + w < dist_[u] || (dist_[v] + w == dist_[u] && manager[v] < manager[u])) {
            dist_[u] = dist_[v] + w;
            manager[u] = manager[v];
        }
    }
    if (isKey[u]) {
        dist_[u] = 0;
        manager[u] = u;
    }
}
void dp2(int u) {
    for (int e = headv[u]; e; e = nxtv[e]) {
        int v = tov[e];
        int w = dep[v] - dep[u];
        if (dist_[u] + w < dist_[v] || (dist_[u] + w == dist_[v] && manager[u] < manager[v])) {
            dist_[v] = dist_[u] + w;
            manager[v] = manager[u];
        }
        dp2(v);
    }
}
// 已知u一定是v的祖先节点，u到v之间的大量节点没有被纳入到虚树
	// 这部分节点之前都分配给了manager[u]，现在根据最近距离做重新分配
	// 可能若干节点会重新分配给manager[v]，修正相关的计数
void amend(int u, int v) {
    if (manager[u] == manager[v]) return;
    int x = v;
    for (int p = MAXP - 1; p >= 0; --p) {
        int jump = stjump[x][p];
        if (dep[u] < dep[jump]) {
            int tou = dep[jump] - dep[u] + dist_[u];
            int tov = dep[v] - dep[jump] + dist_[v];
            if (tov < tou || (tov == tou && manager[v] < manager[u])) {
                x = jump;
            }
        }
    }
    int delta = siz[x] - siz[v];
    ans[manager[u]] -= delta;
    ans[manager[v]] += delta;
}
void dp3(int u) {
    ans[manager[u]] += siz[u];
    for (int e = headv[u]; e; e = nxtv[e]) {
        int v = tov[e];
        amend(u, v);
        ans[manager[u]] -= siz[v];
        dp3(v);
    }
}
void compute() {
    for (int i = 1; i <= k; ++i) {
        arr[i] = order[i];
    }
    for (int i = 1; i <= k; ++i) {
        isKey[arr[i]] = true;
        ans[arr[i]] = 0;
    }
    int tree = buildVirtualTree();
    dp1(tree);
    dp2(tree);
    dp3(tree);
    for (int i = 1; i <= k; ++i) {
        isKey[arr[i]] = false;
    }
}
void solve() {
    cin >> n;
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        addEdgeG(u, v);
        addEdgeG(v, u);
    }
    dfs(1, 0);
    cin >> q;
    for (int t = 1; t <= q; ++t) {
        cin >> k;
        for (int i = 1; i <= k; ++i) {
            cin >> order[i];
        }
        compute();
        for (int i = 1; i <= k; ++i) {
            cout << ans[order[i]] << " ";
        }
        cout << endl;

// 首先给定k种病毒，每种病毒有初次感染的城市start[i]，还有传播速度speed[i]
// 然后给定m个关键城市，打印每个城市被第几号病毒感染，病毒传播的规则如下
// 病毒的传播按轮次进行，每一轮病毒1先传播，然后是病毒2 .. 直到病毒k，下一轮又从病毒1开始
// 如果第i种病毒已经感染了城市x，当自己传播时，想要感染城市y的条件如下
// 城市x到城市y的路径包含的边数<=speed[i]，城市x到城市y的路径上，除了x所有城市都未被感染
// 一旦城市被某种病毒感染就永久保持，不会再被其他病毒感染，传播一直持续，直到所有城市都被感染
int headg[MAXN], to[MAXN << 1], nxt[MAXN << 1], cntg;
int headv[MAXN], tov[MAXN << 1], nxtv[MAXN << 1], cntv;
int dep[MAXN], dfn[MAXN], stjump[MAXN][MAXP], cntd;
int start_[MAXN], speed[MAXN], query_[MAXN];
int arr[MAXN << 1];
int tmp[MAXN << 2];
int len;
struct Node {
    int id, dist, time, virus;
    bool operator < (const Node &o) const {
        if (time != o.time) return time > o.time;
        return virus > o.virus;
    }
};
priority_queue<Node> heap;
bool vis[MAXN];
int minTime[MAXN], findVirus[MAXN];
void addEdgeG(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = headg[u];
    headg[u] = cntg;
}
void addEdgeV(int u, int v) {
    tov[++cntv] = v;
    nxtv[cntv] = headv[u];
    headv[u] = cntv;
}
bool cmpDfn(int a, int b) {
    return dfn[a] < dfn[b];
}
void dfs(int u, int f) {
    dep[u] = dep[f] + 1;
    dfn[u] = ++cntd;
    stjump[u][0] = f;
    for (int p = 1; p < MAXP; ++p) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = headg[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f) continue;
        dfs(v, u);
    }
}
int getLca(int a, int b) {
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
int buildVirtualTree() {
    int tot = 0;
    for (int i = 1; i <= k; ++i) {
        arr[++tot] = start_[i];
    }
    for (int i = 1; i <= m; ++i) {
        arr[++tot] = query_[i];
    }
    sort(arr + 1, arr + tot + 1, cmpDfn);
    len = 0;
    for (int i = 1; i < tot; ++i) {
        tmp[++len] = arr[i];
        tmp[++len] = getLca(arr[i], arr[i + 1]);
    }
    tmp[++len] = arr[tot];
    sort(tmp + 1, tmp + len + 1, cmpDfn);
    len = unique(tmp + 1, tmp + len + 1) - tmp - 1;
    cntv = 0;
    for (int i = 1; i <= len; ++i) {
        headv[tmp[i]] = 0;
    }
    for (int i = 1; i < len; ++i) {
        int lca = getLca(tmp[i], tmp[i + 1]);
        addEdgeV(lca, tmp[i + 1]);
        addEdgeV(tmp[i + 1], lca);
    }
    return tmp[1];
}
void dijkstra() {
    for (int i = 1; i <= len; ++i) {
        int u = tmp[i];
        minTime[u] = n + 1;
        findVirus[u] = k + 1;
        vis[u] = false;
    }
    for (int i = 1; i <= k; ++i) {
        int s = start_[i];
        minTime[s] = 0;
        findVirus[s] = i;
        heap.push({s, 0, 0, i});
    }
    while (!heap.empty()) {
        Node cur = heap.top();
        heap.pop();
        int u = cur.id;
        int udist = cur.dist;
        int uvirus = cur.virus;
        if (vis[u]) continue;
        vis[u] = true;
        for (int e = headv[u]; e; e = nxtv[e]) {
            int v = tov[e];
            if (vis[v]) continue;
            int vdist = udist + abs(dep[u] - dep[v]);
            int vtime = (vdist + speed[uvirus] - 1) / speed[uvirus];
            if (vtime < minTime[v] || (vtime == minTime[v] && uvirus < findVirus[v])) {
                minTime[v] = vtime;
                findVirus[v] = uvirus;
                heap.push({v, vdist, vtime, uvirus});
            }
        }
    }
}
