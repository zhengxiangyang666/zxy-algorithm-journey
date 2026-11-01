#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 20005;

int n;
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], weight[MAXN << 1], cntg;
bool vis[MAXN];
int siz[MAXN];
int cur[3], all[3];

int myGcd(int a, int b) {
    return b == 0 ? a : myGcd(b, a % b);
}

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

void dfs(int u, int f, int dis) {
    ++cur[dis % 3];
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f || vis[v]) continue;
        dfs(v, u, dis + weight[e]);
    }
}

int calc(int u) {
    int ans = 1;
    all[0] = all[1] = all[2] = 0;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        int w = weight[e];
        if (vis[v]) continue;
        cur[0] = cur[1] = cur[2] = 0;
        dfs(v, u, w);
        ans += all[0] * cur[0] * 2 + all[1] * cur[2] * 2 + all[2] * cur[1] * 2 + cur[0] * 2;
        all[0] += cur[0];
        all[1] += cur[1];
        all[2] += cur[2];
    }
    return ans;
}

int divide(int u) {
    int ans = 0;
    vis[u] = true;
    ans += calc(u);
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v]) continue;
        ans += divide(getCentroid(v, u));
    }
    return ans;
}

void solve() {
    cin >> n;
    for (int i = 1; i < n; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        addEdge(u, v, w);
        addEdge(v, u, w);
    }
    int centroid = getCentroid(1, 0);
    int a = divide(centroid);
    int b = n * n;
    int c = myGcd(a, b);
    a /= c;
    b /= c;
    cout << a << "/" << b << endl;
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

const int MAXN = 10005;
const int MAXM = 105;
const int MAXV = 10000005;

int n, m;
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
    for (int i = 1; i <= m; ++i) {
        cin >> query[i];
        maxk = max(maxk, query[i]);
    }
    divide(getCentroid(1, 0));
    for (int i = 1; i <= m; ++i) {
        cout << (ans[i] ? "AYE" : "NAY") << endl;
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
const int MAXK = 1000005;
const int INF = 1000000001;

int n, k;
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], weight[MAXN << 1], cntg;
bool vis[MAXN];
int siz[MAXN];

int curDis[MAXN], curEdge[MAXN], cntc;
int allDis[MAXN], cnta;
int dp[MAXK];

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

void dfs(int u, int f, int dis, int edge) {
    if (dis > k) return;
    curDis[++cntc] = dis;
    curEdge[cntc] = edge;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f || vis[v]) continue;
        dfs(v, u, dis + weight[e], edge + 1);
    }
}

int calc(int u) {
    int ans = INF;
    cnta = 0;
    dp[0] = 0;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v]) continue;
        cntc = 0;
        dfs(v, u, weight[e], 1);
        for (int i = 1; i <= cntc; ++i) {
            if (k - curDis[i] >= 0) {
                ans = min(ans, dp[k - curDis[i]] + curEdge[i]);
            }
        }
        for (int i = 1; i <= cntc; ++i) {
            allDis[++cnta] = curDis[i];
            dp[curDis[i]] = min(dp[curDis[i]], curEdge[i]);
        }
    }
    for (int i = 1; i <= cnta; ++i) {
        dp[allDis[i]] = INF;
    }
    return ans;
}

int divide(int u) {
    vis[u] = true;
    int ans = calc(u);
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v]) continue;
        ans = min(ans, divide(getCentroid(v, u)));
    }
    return ans;
}

void solve() {
    cin >> n >> k;
    for (int i = 1; i < n; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        ++u;
        ++v;
        addEdge(u, v, w);
        addEdge(v, u, w);
    }
    fill(dp, dp + k + 1, INF);
    int ans = divide(getCentroid(1, 0));
    if (ans == INF) {
        ans = -1;
    }
    cout << ans << endl;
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

const int MAXN = 50005;

int n, k;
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
}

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
}

void solve() {
    cin >> n;
    for (int i = 1; i < n; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        addEdge(u, v, w);
        addEdge(v, u, w);
    }
    cin >> k;
    cout << divide(getCentroid(1, 0)) << endl;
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

int t, n, m;
int headg[MAXN], tog[MAXN << 1], nextg[MAXN << 1], cntg;
int headq[MAXN], nextq[MAXN], dis[MAXN], qid[MAXN], cntq;
bool vis[MAXN];
int siz[MAXN];
int nodeCnt[MAXN];
int maxEdge;
int needArr[MAXN], qidArr[MAXN], cnta;
int ans[MAXN];

void addEdge(int u, int v) {
    tog[++cntg] = v;
    nextg[cntg] = headg[u];
    headg[u] = cntg;
}

void addQuery(int u, int k, int id) {
    nextq[++cntq] = headq[u];
    dis[cntq] = k;
    qid[cntq] = id;
    headq[u] = cntq;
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

void dfs(int u, int f, int edge) {
    ++nodeCnt[edge];
    maxEdge = max(maxEdge, edge);
    for (int e = headq[u]; e; e = nextq[e]) {
        if (dis[e] >= edge) {
            needArr[++cnta] = dis[e] - edge;
            qidArr[cnta] = qid[e];
        }
    }
    for (int e = headg[u]; e; e = nextg[e]) {
        int v = tog[e];
        if (v == f || vis[v]) continue;
        dfs(v, u, edge + 1);
    }
}

void calc(int u, int edge, int effect) {
    cnta = 0;
    maxEdge = 0;
    dfs(u, 0, edge);
    for (int i = 1; i <= cnta; ++i) {
        ans[qidArr[i]] += nodeCnt[needArr[i]] * effect;
    }
    for (int v = 0; v <= maxEdge; ++v) {
        nodeCnt[v] = 0;
    }
}

void divide(int u) {
    vis[u] = true;
    calc(u, 0, 1);
    for (int e = headg[u]; e; e = nextg[e]) {
        int v = tog[e];
        if (vis[v]) continue;
        calc(v, 1, -1);
        divide(getCentroid(v, u));
    }
}

void prepare() {
    cntg = 0;
    cntq = 0;
    for (int i = 1; i <= n; ++i) {
        headg[i] = 0;
        headq[i] = 0;
        vis[i] = false;
    }
    for (int i = 1; i <= m; ++i) {
        ans[i] = 0;
    }
}

void solve() {
    cin >> t;
    for (int c = 1; c <= t; ++c) {
        cin >> n >> m;
        prepare();
        for (int i = 1; i < n; ++i) {
            int u, v;
            cin >> u >> v;
            addEdge(u, v);
            addEdge(v, u);
        }
        for (int i = 1; i <= m; ++i) {
            int x, k;
            cin >> x >> k;
            addQuery(x, k, i);
        }
        divide(getCentroid(1, 0));
        for (int i = 1; i <= m; ++i) {
            cout << ans[i] << endl;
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

const int MAXN = 200005;
const int INF = 1000000001;

int n, k;
int color[MAXN];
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

void solve() {
    cin >> n >> k;
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }
    for (int i = 1; i <= n; ++i) {
        cin >> color[i];
        addNode(color[i], i);
    }
    int ans = divide(getCentroid(1, 0));
    cout << (ans - 1) << endl;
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
const i64 INF = 1LL << 60;

int n, m, limitl, limitr;
int val[MAXN];
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], color[MAXN << 1], cntg;
i64 preTree[MAXN << 2], curTree[MAXN << 2];
i64 f[MAXN];
bool vis[MAXN];
int siz[MAXN];
pair<int, int> edgeArr[MAXN];
int cnte, mxdep;

void addEdge(int u, int v, int c) {
    to[++cntg] = v;
    color[cntg] = c;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void build(i64 tree[], int l, int r, int i) {
    tree[i] = -INF;
    if (l < r) {
        int mid = (l + r) >> 1;
        build(tree, l, mid, i << 1);
        build(tree, mid + 1, r, i << 1 | 1);
    }
}

void clear(i64 tree[], int l, int r, int i) {
    if (tree[i] == -INF) return;
    tree[i] = -INF;
    if (l < r) {
        int mid = (l + r) >> 1;
        clear(tree, l, mid, i << 1);
        clear(tree, mid + 1, r, i << 1 | 1);
    }
}

void update(i64 tree[], int pos, i64 v, int l, int r, int i) {
    if (l == r) {
        tree[i] = max(tree[i], v);
        return;
    }
    int mid = (l + r) >> 1;
    if (pos <= mid) {
        update(tree, pos, v, l, mid, i << 1);
    } else {
        update(tree, pos, v, mid + 1, r, i << 1 | 1);
    }
    tree[i] = max(tree[i << 1], tree[i << 1 | 1]);
}

i64 query(i64 tree[], int ql, int qr, int l, int r, int i) {
    if (ql <= l && r <= qr) {
        return tree[i];
    }
    int mid = (l + r) >> 1;
    i64 ans = -INF;
    if (ql <= mid) {
        ans = max(ans, query(tree, ql, qr, l, mid, i << 1));
    }
    if (qr > mid) {
        ans = max(ans, query(tree, ql, qr, mid + 1, r, i << 1 | 1));
    }
    return ans;
}

void getSize(int u, int fa) {
    siz[u] = 1;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa || vis[v]) continue;
        getSize(v, u);
        siz[u] += siz[v];
    }
}

int getCentroid(int u, int fa) {
    getSize(u, fa);
    int half = siz[u] >> 1;
    bool find = false;
    while (!find) {
        find = true;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == fa || vis[v] || siz[v] <= half) continue;
            fa = u;
            u = v;
            find = false;
            break;
        }
    }
    return u;
}

void dfs(int u, int fa, int pc, int d, i64 s) {
    if (d > limitr) return;
    f[d] = max(f[d], s);
    mxdep = max(mxdep, d);
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e], c = color[e];
        if (v == fa || vis[v]) continue;
        dfs(v, u, c, d + 1, s + (c == pc ? 0 : val[c]));
    }
}

bool cmpColor(const pair<int, int> &a, const pair<int, int> &b) {
    return a.second < b.second;
}

i64 calc(int u) {
    cnte = 0;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v]) continue;
        edgeArr[++cnte] = {v, color[e]};
    }
    sort(edgeArr + 1, edgeArr + cnte + 1, cmpColor);
    update(preTree, 0, 0, 0, n, 1);
    i64 ans = -INF;
    int mxg = 0;
    for (int k = 1; k <= cnte; ++k) {
        int v = edgeArr[k].first;
        int c = edgeArr[k].second;
        if (k > 1 && edgeArr[k - 1].second != c) {
            for (int d = 1; d <= mxg; ++d) {
                update(preTree, d, query(curTree, d, d, 0, n, 1), 0, n, 1);
            }
            clear(curTree, 0, n, 1);
            mxg = 0;
        }
        mxdep = 0;
        dfs(v, u, c, 1, val[c]);
        for (int d = 1; d <= mxdep; ++d) {
            int l = max(0, limitl - d);
            int r = limitr - d;
            ans = max(ans, query(preTree, l, r, 0, n, 1) + f[d]);
            ans = max(ans, query(curTree, l, r, 0, n, 1) + f[d] - val[c]);
        }
        for (int d = 1; d <= mxdep; ++d) {
            update(curTree, d, f[d], 0, n, 1);
            f[d] = -INF;
        }
        mxg = max(mxg, mxdep);
    }
    clear(preTree, 0, n, 1);
    clear(curTree, 0, n, 1);
    return ans;
}

i64 divide(int u) {
    vis[u] = true;
    i64 ans = calc(u);
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v]) continue;
        ans = max(ans, divide(getCentroid(v, u)));
    }
    return ans;
}

void solve() {
    cin >> n >> m >> limitl >> limitr;
    for (int i = 1; i <= m; ++i) {
        cin >> val[i];
    }
    for (int i = 1; i < n; ++i) {
        int u, v, c;
        cin >> u >> v >> c;
        addEdge(u, v, c);
        addEdge(v, u, c);
    }
    for (int i = 1; i <= limitr; ++i) {
        f[i] = -INF;
    }
    build(preTree, 0, n, 1);
    build(curTree, 0, n, 1);
    cout << divide(getCentroid(1, 0)) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}类似二分

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
const int INF = 1000000001;

int n, m;
int a[MAXN], b[MAXN];
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], weight[MAXN << 1], cntg;
bool vis[MAXN];
int siz[MAXN];
int tree_[MAXN], dist_[MAXN];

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

void dfs(int u, int f, int d, int t) {
    tree_[u] = t;
    dist_[u] = d;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f) continue;
        dfs(v, u, d + weight[e], t);
    }
}

int compute() {
    int ans = INF;
    int u = getCentroid(1, 0);
    while (!vis[u]) {
        vis[u] = true;
        tree_[u] = u;
        dist_[u] = 0;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            int w = weight[e];
            dfs(v, u, w, v);
        }
        int maxDist = 0, son = 0;
        for (int i = 1; i <= m; ++i) {
            int curDist = dist_[a[i]] + dist_[b[i]];
            int t1 = tree_[a[i]];
            int t2 = tree_[b[i]];
            if (maxDist < curDist) {
                maxDist = curDist;
                son = (t1 == t2) ? t1 : 0;
            } else if (maxDist == curDist && (t1 != t2 || t1 != son)) {
                son = 0;
            }
        }
        ans = min(ans, maxDist);
        if (son == 0) break;
        u = getCentroid(son, u);
    }
    return ans;
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i < n; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        addEdge(u, v, w);
        addEdge(v, u, w);
    }
    for (int i = 1; i <= m; ++i) {
        cin >> a[i] >> b[i];
    }
    cout << compute() << endl;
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

const int MAXN = 505;
const int MAXM = 4005;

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
}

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

void solve() {
    cin >> t;
    for (int k = 1; k <= t; ++k) {
        cin >> n >> m;
        for (int i = 1; i <= n; ++i) {
            cin >> v[i];
        }
        for (int i = 1; i <= n; ++i) {
            cin >> c[i];
        }
        for (int i = 1; i <= n; ++i) {
            cin >> d[i];
        }
        prepare();
        for (int i = 1; i < n; ++i) {
            int u, v;
            cin >> u >> v;
            addEdge(u, v);
            addEdge(v, u);
        }
        cout << divide(getCentroid(1, 0)) << endl;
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
const int NEG = -1000000000;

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
//添加多余的并不会影响结果
const int MAXN = 200005;
const int MAXM = 1000005;
const int MAXP = 10000005;
const i64 INF = 1LL << 60;

int n, m;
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
        }
    }
}

void solve() {
    cin >> n;
    for (int i = 1; i < n; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        addEdge(u, v, w);
        addEdge(v, u, w);
    }
    cin >> m;
    for (int i = 1; i <= m; ++i) {
        cin >> qx[i] >> qy[i];
        qid[i] = i;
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

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
using u64 = unsigned long long;

const int MAXN = 100005;
const int BASE = 499;

int t, n, m;
char val[MAXN], str_[MAXN];
int a[MAXN], b[MAXN];
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], cntg;
u64 pre[MAXN], suf[MAXN];
bool vis[MAXN];
int siz[MAXN];
int deep[MAXN];
u64 curp[MAXN], curs[MAXN], allp[MAXN], alls[MAXN];
i64 ans;

void addEdge(int u, int v) {
    to[++cntg] = v;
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

void dfs(int u, int f, int dep, u64 hash) {
    deep[u] = dep;
    hash = hash * BASE + val[u] - 'A' + 1;
    if (hash == pre[dep]) {
        curp[(dep - 1) % m + 1]++;
        ans += alls[m - (dep - 1) % m];
    }
    if (hash == suf[dep]) {
        curs[(dep - 1) % m + 1]++;
        ans += allp[m - (dep - 1) % m];
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f || vis[v]) continue;
        dfs(v, u, dep + 1, hash);
        deep[u] = max(deep[u], deep[v]);
    }
}

void calc(int u) {
    int maxDep = 0;
    allp[1] = alls[1] = 1;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v]) continue;
        dfs(v, u, 2, val[u] - 'A' + 1);
        int curDep = min(deep[v], m);
        for (int i = 1; i <= curDep; ++i) {
            allp[i] += curp[i];
            alls[i] += curs[i];
            curp[i] = curs[i] = 0;
        }
        maxDep = max(maxDep, curDep);
    }
    for (int i = 1; i <= maxDep; ++i) {
        allp[i] = alls[i] = 0;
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

void prepare() {
    cntg = 0;
    ans = 0;
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        vis[i] = false;
    }
    for (int i = 1; i < n; ++i) {
        addEdge(a[i], b[i]);
        addEdge(b[i], a[i]);
    }
    u64 tmp = 1;
    for (int i = 1; i <= n; ++i) {
        pre[i] = pre[i - 1] + tmp * (str_[(i - 1) % m + 1] - 'A' + 1);
        suf[i] = suf[i - 1] + tmp * (str_[m - (i - 1) % m] - 'A' + 1);
        tmp = tmp * BASE;
    }
}

void solve() {
    cin >> t;
    for (int k = 1; k <= t; ++k) {
        cin >> n >> m;
        for (int i = 1; i <= n; ++i) {
            cin >> val[i];
        }
        for (int i = 1; i < n; ++i) {
            cin >> a[i] >> b[i];
        }
        for (int i = 1; i <= m; ++i) {
            cin >> str_[i];
        }
        prepare();
        divide(getCentroid(1, 0));
        cout << ans << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
