#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
const int MAXP = 20;

int n, q, k;

int headg[MAXN], to[MAXN << 1], nxt[MAXN << 1], cntg;
int headv[MAXN], tov[MAXN], nxtv[MAXN], cntv;

int dep[MAXN], dfn[MAXN], stjump[MAXN][MAXP], cntd;
int arr[MAXN];
bool isKey[MAXN];
int tmp[MAXN << 1];
int siz[MAXN], cost[MAXN];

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

void treeDp(int u) {
    cost[u] = 0;
    siz[u] = 0;
    for (int e = headv[u]; e; e = nxtv[e]) {
        int v = tov[e];
        treeDp(v);
        cost[u] += cost[v];
        siz[u] += siz[v];
    }
    if (isKey[u]) {
        cost[u] += siz[u];
        siz[u] = 1;
    } else if (siz[u] > 1) {
        ++cost[u];
        siz[u] = 0;
    }
}

int compute() {
    for (int i = 1; i <= k; ++i) {
        isKey[arr[i]] = true;
    }
    bool check = true;
    for (int i = 1; i <= k; ++i) {
        if (isKey[stjump[arr[i]][0]]) {
            check = false;
            break;
        }
    }
    int ans = -1;
    if (check) {
        int tree = buildVirtualTree();
        treeDp(tree);
        ans = cost[tree];
    }
    for (int i = 1; i <= k; ++i) {
        isKey[arr[i]] = false;
    }
    return ans;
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
        cout << compute() << endl;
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 500005;
const int MAXP = 20;

int n, q, k;

int headg[MAXN], to[MAXN << 1], nxt[MAXN << 1], weightg[MAXN << 1], cntg;
int headv[MAXN], tov[MAXN], nxtv[MAXN], weightv[MAXN], cntv;

int dep[MAXN], dfn[MAXN], stjump[MAXN][MAXP], mindist[MAXN][MAXP], cntd;
int arr[MAXN];
bool isKey[MAXN];
int tmp[MAXN << 1];
i64 cost[MAXN];

void addEdgeG(int u, int v, int w) {
    to[++cntg] = v;
    weightg[cntg] = w;
    nxt[cntg] = headg[u];
    headg[u] = cntg;
}

void addEdgeV(int u, int v, int w) {
    tov[++cntv] = v;
    weightv[cntv] = w;
    nxtv[cntv] = headv[u];
    headv[u] = cntv;
}

bool cmpDfn(int a, int b) {
    return dfn[a] < dfn[b];
}

void dfs(int u, int f, int w) {
    dep[u] = dep[f] + 1;
    dfn[u] = ++cntd;
    stjump[u][0] = f;
    mindist[u][0] = w;
    for (int p = 1; p < MAXP; ++p) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
        mindist[u][p] = min(mindist[u][p - 1], mindist[stjump[u][p - 1]][p - 1]);
    }
    for (int e = headg[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f) continue;
        dfs(v, u, weightg[e]);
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

int getDist(int u, int v) {
    int dist = 100000001;
    for (int p = MAXP - 1; p >= 0; --p) {
        if (dep[stjump[v][p]] >= dep[u]) {
            dist = min(dist, mindist[v][p]);
            v = stjump[v][p];
        }
    }
    return dist;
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
        int lca = getLca(tmp[i], tmp[i + 1]);
        addEdgeV(lca, tmp[i + 1], getDist(lca, tmp[i + 1]));
    }
    return tmp[1];
}

void dp(int u) {
    for (int e = headv[u]; e; e = nxtv[e]) {
        dp(tov[e]);
    }
    cost[u] = 0;
    for (int e = headv[u]; e; e = nxtv[e]) {
        int v = tov[e];
        int w = weightv[e];
        if (isKey[v]) {
            cost[u] += w;
        } else {
            cost[u] += min(cost[v], (i64)w);
        }
    }
}

i64 compute() {
    for (int i = 1; i <= k; ++i) {
        isKey[arr[i]] = true;
    }
    int tree = buildVirtualTree();
    dp(tree);
    for (int i = 1; i <= k; ++i) {
        isKey[arr[i]] = false;
    }
    return cost[tree];
}

void solve() {
    cin >> n;
    for (int i = 1; i < n; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        addEdgeG(u, v, w);
        addEdgeG(v, u, w);
    }
    dfs(1, 0, 0);
    cin >> q;
    for (int t = 1; t <= q; ++t) {
        cin >> k;
        for (int i = 1; i <= k; ++i) {
            cin >> arr[i];
        }
        cout << compute() << endl;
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

const int MAXN = 300005;
const int MAXP = 20;

int n, q, k;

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

const int MAXN = 200005;
const int MAXP = 20;

int n, q, k, m;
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

void solve() {
    cin >> n;
    for (int i = 1; i < n; ++i) {
        int x, y;
        cin >> x >> y;
        addEdgeG(x, y);
        addEdgeG(y, x);
    }
    dfs(1, 0);
    cin >> q;
    for (int t = 1; t <= q; ++t) {
        cin >> k >> m;
        for (int i = 1; i <= k; ++i) {
            cin >> start_[i] >> speed[i];
        }
        for (int i = 1; i <= m; ++i) {
            cin >> query_[i];
        }
        while (!heap.empty()) heap.pop();
        buildVirtualTree();
        dijkstra();
        for (int i = 1; i <= m; ++i) {
            cout << findVirus[query_[i]] << " ";
        }
        cout << endl;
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
const int MAXP = 20;

int n, m;

int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], weight[MAXN << 1], cntg;
int dep[MAXN], dfn[MAXN], seg[MAXN], stjump[MAXN][MAXP], cntd;
i64 dist_[MAXN];

int arr[MAXN];
bool treasure[MAXN];
set<int> st;
i64 ans[MAXN];

void addEdge(int u, int v, int w) {
    to[++cntg] = v;
    weight[cntg] = w;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void dfs(int u, int f, int w) {
    dep[u] = dep[f] + 1;
    dfn[u] = ++cntd;
    seg[cntd] = u;
    dist_[u] = dist_[f] + w;
    stjump[u][0] = f;
    for (int p = 1; p < MAXP; ++p) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f) continue;
        dfs(v, u, weight[e]);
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

i64 getDist(int x, int y) {
    return dist_[x] + dist_[y] - 2 * dist_[getLca(x, y)];
}

void compute() {
    i64 curAns = 0;
    for (int i = 1; i <= m; ++i) {
        int nodeId = arr[i];
        int dfnId = dfn[nodeId];
        if (!treasure[nodeId]) {
            treasure[nodeId] = true;
            st.insert(dfnId);
        } else {
            treasure[nodeId] = false;
            st.erase(dfnId);
        }
        if (st.size() <= 1) {
            curAns = 0;
        } else {
            auto itLow = st.lower_bound(dfnId);
            int low = (itLow == st.begin()) ? *st.rbegin() : *prev(itLow);
            auto itHigh = st.upper_bound(dfnId);
            int high = (itHigh == st.end()) ? *st.begin() : *itHigh;
            low = seg[low];
            high = seg[high];
            i64 delta = getDist(nodeId, low) + getDist(nodeId, high) - getDist(low, high);
            if (treasure[nodeId]) {
                curAns += delta;
            } else {
                curAns -= delta;
            }
        }
        ans[i] = curAns;
    }
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i < n; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        addEdge(u, v, w);
        addEdge(v, u, w);
    }
    dfs(1, 0, 0);
    for (int i = 1; i <= m; ++i) {
        cin >> arr[i];
    }
    compute();
    for (int i = 1; i <= m; ++i) {
        cout << ans[i] << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
