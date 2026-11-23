// 一共有n个点，每个点有两个小球，每个点给定两个小球的编号
// 一共有n-1条无向边，所有节点连成一棵树
// 对i号点，2 <= i <= n，都计算如下问题的答案并打印
// 从1号点到i号点的最短路径上，每个点只能拿一个小球，最多能拿几个编号不同的小球
int n, m, q, k;
int edge[MAXN][3];
int queries[MAXN][4];
int father[MAXN], siz[MAXN];
int rollback[MAXN << 1][2];
int opsize;
bool ans[MAXN];
int find(int i) {
    while (i != father[i]) {
        i = father[i];
    }
    return i;
}
void unite(int x, int y) {
    int fx = find(x);
    int fy = find(y);
    if (siz[fx] < siz[fy]) {
        swap(fx, fy);
    }
    father[fy] = fx;
    siz[fx] += siz[fy];
    rollback[++opsize][0] = fx;
    rollback[opsize][1] = fy;
}
void undo() {
    int fx = rollback[opsize][0];
    int fy = rollback[opsize--][1];
    father[fy] = fy;
    siz[fx] -= siz[fy];
}
bool cmpEdge(const int a[], const int b[]) {
    return a[2] < b[2];
}
bool cmpQuery(const int a[], const int b[]) {
    if (a[2] != b[2]) return a[2] < b[2];
    return a[3] < b[3];
}
void prepare() {
    for (int i = 1; i <= n; ++i) {
        father[i] = i;
        siz[i] = 1;
    }
    sort(edge + 1, edge + m + 1, cmpEdge);
    sort(queries + 1, queries + k + 1, cmpQuery);
    for (int i = 1; i <= q; ++i) {
        ans[i] = true;
    }
}
void compute() {
    int ei = 1;
    for (int l = 1, r = 1; l <= k; l = ++r) {
        while (r + 1 <= k && queries[l][2] == queries[r + 1][2] && queries[l][3] == queries[r + 1][3]) {
            ++r;
        }
        for (; ei <= m && edge[ei][2] < queries[l][2]; ++ei) {
            if (find(edge[ei][0]) != find(edge[ei][1])) {
                unite(edge[ei][0], edge[ei][1]);
            }
        }
        int queryId = queries[l][3];
        if (!ans[queryId]) {
            continue;
        }
        int unionCnt = 0;
        for (int i = l; i <= r; ++i) {
            if (find(queries[i][0]) == find(queries[i][1])) {
                ans[queryId] = false;
                break;
            } else {
                unite(queries[i][0], queries[i][1]);
                ++unionCnt;
            }
        }
        for (int i = 1; i <= unionCnt; ++i) {
            undo();
        }
    }
}
void solve() {
    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        cin >> edge[i][0] >> edge[i][1] >> edge[i][2];
    }
    cin >> q;
    k = 0;
    for (int i = 1; i <= q; ++i) {
        int s;
        cin >> s;
        for (int j = 1; j <= s; ++j) {
            int ei;
            cin >> ei;
            ++k;
            queries[k][0] = edge[ei][0];
            queries[k][1] = edge[ei][1];
            queries[k][2] = edge[ei][2];
            queries[k][3] = i;
        }
    }
    prepare();
    compute();

// 一共有n个人，每个人给定组号，一共有m条边，代表两人之间有矛盾
// 一共有k个小组，可能有的组没人，但是组依然存在
// 假设组a和组b，两个组的人一起去团建，组a和组b的所有人，可以重新打乱
// 如果所有人最多分成两个集团，每人都要参加划分，并且每个集团的内部不存在矛盾
// 那么组a和组b就叫做一个"合法组对"，注意，组b和组a就不用重复计算了
// 一共有k个组，随意选两个组的情况很多，计算一共有多少个"合法组对"
int n, m, k;
int team[MAXN];
int edge[MAXN][2];
int crossEdge[MAXN][4];
int cnt = 0;
bool conflict[MAXN];
int father[MAXN << 1], siz[MAXN << 1];
int rollback[MAXN << 1][2];
int opsize;
int find(int i) {
    while (i != father[i]) {
        i = father[i];
    }
    return i;
}
void unite(int x, int y) {
    int fx = find(x);
    int fy = find(y);
    if (siz[fx] < siz[fy]) {
        swap(fx, fy);
    }
    father[fy] = fx;
    siz[fx] += siz[fy];
    rollback[++opsize][0] = fx;
    rollback[opsize][1] = fy;
}
void undo() {
    int fx = rollback[opsize][0];
    int fy = rollback[opsize--][1];
    father[fy] = fy;
    siz[fx] -= siz[fy];
}
void filter() {
    for (int i = 1; i <= 2 * n; ++i) {
        father[i] = i;
        siz[i] = 1;
    }
    for (int i = 1; i <= m; ++i) {
        int u = edge[i][0];
        int v = edge[i][1];
        if (team[u] == team[v]) {
            if (conflict[team[u]]) {
                continue;
            }
            if (find(u) == find(v)) {
                --k;
                conflict[team[u]] = true;
            } else {
                unite(u, v + n);
                unite(v, u + n);
            }
        } else {
            if (team[u] > team[v]) {
                swap(u, v);
            }
            ++cnt;
            crossEdge[cnt][0] = u;
            crossEdge[cnt][1] = team[u];
            crossEdge[cnt][2] = v;
            crossEdge[cnt][3] = team[v];
        }
    }
}
bool cmpCross(const int a[], const int b[]) {
    if (a[1] != b[1]) return a[1] < b[1];
    return a[3] < b[3];
}
i64 compute() {
    sort(crossEdge + 1, crossEdge + cnt + 1, cmpCross);
    i64 ans = (i64)k * (k - 1) / 2;
    for (int l = 1, r = 1; l <= cnt; l = ++r) {
        int uteam = crossEdge[l][1];
        int vteam = crossEdge[l][3];
        while (r + 1 <= cnt && crossEdge[r + 1][1] == uteam && crossEdge[r + 1][3] == vteam) {
            ++r;
        }
        if (conflict[uteam] || conflict[vteam]) {
            continue;
        }
        int unionCnt = 0;
        for (int i = l; i <= r; ++i) {
            int u = crossEdge[i][0];
            int v = crossEdge[i][2];
            if (find(u) == find(v)) {
                --ans;
                break;
            } else {
                unite(u, v + n);
                unite(v, u + n);
                unionCnt += 2;
            }
        }
        for (int i = 1; i <= unionCnt; ++i) {
            undo();
        }
    }
    return ans;
}
