#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
//ek算法，复杂度nm方
const int MAXN = 205;
const int MAXM = 5005;
const i64 INF = 1LL << 60;

int n, m;
int head[MAXN], to[MAXM << 1], nxt[MAXM << 1], limit[MAXM << 1], cntg;
i64 flow[MAXN];
int pre[MAXN];
int que[MAXN];

void addEdge(int u, int v, int w) {
    to[++cntg] = v;
    limit[cntg] = w;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void bfs(int s, int t) {
    fill(flow + 1, flow + n + 1, -1);
    flow[s] = INF;
    int l = 1, r = 0;
    que[++r] = s;
    while (l <= r) {
        int u = que[l++];
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            int lim = limit[e];
            if (lim > 0 && flow[v] == -1) {
                flow[v] = min(flow[u], (i64)lim);
                pre[v] = e;
                if (v == t) return;
                que[++r] = v;
            }
        }
    }
}
i64 maxflow(int s, int t) {
    i64 ans = 0;
    bfs(s, t);
    while (flow[t] != -1) {
        ans += flow[t];
        for (int u = t; u != s; u = to[pre[u] ^ 1]) {
            limit[pre[u]] -= flow[t];
            limit[pre[u] ^ 1] += flow[t];
        }
        bfs(s, t);
    }
    return ans;
}

void solve() {
    int s, t;
    cin >> n >> m >> s >> t;
    cntg = 1;
    for (int i = 1; i <= m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        addEdge(u, v, w);
        addEdge(v, u, 0);
    }
    cout << maxflow(s, t) << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

//dinic n方m
//当前弧优化#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 205;
const int MAXM = 5005;
const i64 INF = 1LL << 60;

int n, m;
int head[MAXN], to[MAXM << 1], nxt[MAXM << 1], limit[MAXM << 1], cntg;
int dis[MAXN], cur[MAXN];

void addEdge(int u, int v, int w) {
    to[++cntg] = v;
    limit[cntg] = w;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void bfs(int s) {
    for (int i = 1; i <= n; ++i) {
        dis[i] = n;
        cur[i] = head[i];
    }
    dis[s] = 0;
    queue<int> q;
    q.push(s);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            int lim = limit[e];
            if (dis[v] == n && lim > 0) {
                dis[v] = dis[u] + 1;
                q.push(v);
            }
        }
    }
}

i64 dfs(int u, i64 rest, int t) {
    if (u == t) {
        return rest;
    }
    i64 flow = 0;
    for (int e = cur[u]; e && rest > 0; e = nxt[e]) {
        cur[u] = e;
        int v = to[e];
        int lim = limit[e];
        if (dis[u] + 1 == dis[v] && lim > 0) {
            i64 k = dfs(v, min(rest, (i64)lim), t);
            flow += k;
            rest -= k;
            limit[e] -= k;
            limit[e ^ 1] += k;
        }
    }
    return flow;
}

i64 maxflow(int s, int t) {
    i64 ans = 0;
    bfs(s);
    while (dis[t] != n) {
        ans += dfs(s, INF, t);
        bfs(s);
    }
    return ans;
}

void solve() {
    cin >> n >> m;
    int s, t;
    cin >> s >> t;
    cntg = 1;
    for (int i = 1; i <= m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        addEdge(u, v, w);
        addEdge(v, u, 0);
    }
    cout << maxflow(s, t) << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

//dinic n方m
//当前弧优化
#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1010;
const int MAXM = 100005;
const i64 INF = 1LL << 60;

int n, m;
int head[MAXN], to[MAXM << 1], nxt[MAXM << 1], limit[MAXM << 1], cntg;
int dis[MAXN], cur[MAXN];

void addEdge(int u, int v, int w) {
    to[++cntg] = v;
    limit[cntg] = w;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void bfs(int s) {
    for (int i = 1; i <= n; ++i) {
        dis[i] = n;
        cur[i] = head[i];
    }
    dis[s] = 0;
    queue<int> q;
    q.push(s);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            int lim = limit[e];
            if (dis[v] == n && lim > 0) {
                dis[v] = dis[u] + 1;
                q.push(v);
            }
        }
    }
}

i64 dfs(int u, i64 rest, int t) {
    if (u == t) {
        return rest;
    }
    i64 flow = 0;
    for (int e = cur[u]; e && rest > 0; e = nxt[e]) {
        cur[u] = e;
        int v = to[e];
        int lim = limit[e];
        if (dis[u] + 1 == dis[v] && lim > 0) {
            i64 k = dfs(v, min(rest, (i64)lim), t);
            flow += k;
            rest -= k;
            limit[e] -= k;
            limit[e ^ 1] += k;
        }
    }
    return flow;
}

i64 maxflow(int s, int t) {
    i64 ans = 0;
    bfs(s);
    while (dis[t] != n) {
        ans += dfs(s, INF, t);
        bfs(s);
    }
    return ans;
}

void solve() {
    int nn, p, q;
    cin >> nn >> p >> q;

    int S = 1;
    int r0 = S + 1;
    int d0 = r0 + p;
    int i0 = d0 + q;
    int o0 = i0 + nn;
    int T = o0 + nn;
    n = T;

    cntg = 1;
    for (int i = 1; i <= n; ++i) head[i] = 0;

    for (int i = 0; i < q; ++i) {
        addEdge(S, d0 + i, 1);
        addEdge(d0 + i, S, 0);
    }
    for (int i = 0; i < nn; ++i) {
        addEdge(i0 + i, o0 + i, 1);
        addEdge(o0 + i, i0 + i, 0);
    }
    for (int i = 0; i < p; ++i) {
        addEdge(r0 + i, T, 1);
        addEdge(T, r0 + i, 0);
    }

    for (int i = 0; i < nn; ++i) {
        for (int j = 0; j < p; ++j) {
            int x;
            cin >> x;
            if (x) {
                addEdge(o0 + i, r0 + j, 1);
                addEdge(r0 + j, o0 + i, 0);
            }
        }
    }
    for (int i = 0; i < nn; ++i) {
        for (int j = 0; j < q; ++j) {
            int x;
            cin >> x;
            if (x) {
                addEdge(d0 + j, i0 + i, 1);
                addEdge(i0 + i, d0 + j, 0);
            }
        }
    }

    cout << maxflow(S, T) << '\n';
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

const int MAXN = 20005;
const int MAXM = 100005;
const i64 INF = 1LL << 60;

int n, m;
int head[MAXN], to[MAXM << 1], nxt[MAXM << 1], limit[MAXM << 1], cntg;
int dis[MAXN], cur[MAXN];
int val[MAXN];

void addEdge(int u, int v, int w) {
    to[++cntg] = v;
    limit[cntg] = w;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void bfs(int s) {
    for (int i = 1; i <= n; ++i) {
        dis[i] = n;
        cur[i] = head[i];
    }
    dis[s] = 0;
    queue<int> q;
    q.push(s);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            int lim = limit[e];
            if (dis[v] == n && lim > 0) {
                dis[v] = dis[u] + 1;
                q.push(v);
            }
        }
    }
}

i64 dfs(int u, i64 rest, int t) {
    if (u == t) {
        return rest;
    }
    i64 flow = 0;
    for (int e = cur[u]; e && rest > 0; e = nxt[e]) {
        cur[u] = e;
        int v = to[e];
        int lim = limit[e];
        if (dis[u] + 1 == dis[v] && lim > 0) {
            i64 k = dfs(v, min(rest, (i64)lim), t);
            flow += k;
            rest -= k;
            limit[e] -= k;
            limit[e ^ 1] += k;
        }
    }
    return flow;
}

i64 maxflow(int s, int t) {
    i64 ans = 0;
    bfs(s);
    while (dis[t] != n) {
        ans += dfs(s, INF, t);
        bfs(s);
    }
    return ans;
}

void solve() {
    int nn;
    cin >> m >> nn;

    int nm = m * nn;
    int S = 1;
    int T = nm + 2;
    n = T;

    cntg = 1;
    for (int i = 1; i <= n; ++i) head[i] = 0;

    i64 total = 0;
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= nn; ++j) {
            int id = (i - 1) * nn + j + 1;
            cin >> val[id];
            total += val[id];
        }
    }

    i64 BIG = total + 1;
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= nn; ++j) {
            int id = (i - 1) * nn + j + 1;
            if ((i + j) % 2 == 0) {
                addEdge(S, id, val[id]);
                addEdge(id, S, 0);
                if (j > 1) {
                    addEdge(id, id - 1, BIG);
                    addEdge(id - 1, id, 0);
                }
                if (j < nn) {
                    addEdge(id, id + 1, BIG);
                    addEdge(id + 1, id, 0);
                }
                if (i > 1) {
                    addEdge(id, id - nn, BIG);
                    addEdge(id - nn, id, 0);
                }
                if (i < m) {
                    addEdge(id, id + nn, BIG);
                    addEdge(id + nn, id, 0);
                }
            } else {
                addEdge(id, T, val[id]);
                addEdge(T, id, 0);
            }
        }
    }

    cout << total - maxflow(S, T) << '\n';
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

const int MAXV = 1005;
const int MAXG = 1000005;
const int MAXE = 2100005;
const i64 INF = 1LL << 60;

int V, E, N, K;
int eh[MAXV], et[MAXG], en[MAXG], ew[MAXG], ecnt;
i64 dst[MAXV][MAXV];
int cnt[MAXV];

int n;
int head[MAXV * 2 + 5], to[MAXE], nxt[MAXE], limit[MAXE], cntg;
int dis[MAXV * 2 + 5], cur[MAXV * 2 + 5];

void addEdge(int u, int v, int w) {
    to[++cntg] = v;
    limit[cntg] = w;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void bfs(int s) {
    for (int i = 1; i <= n; ++i) {
        dis[i] = n;
        cur[i] = head[i];
    }
    dis[s] = 0;
    queue<int> q;
    q.push(s);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            int lim = limit[e];
            if (dis[v] == n && lim > 0) {
                dis[v] = dis[u] + 1;
                q.push(v);
            }
        }
    }
}

i64 dfs(int u, i64 rest, int t) {
    if (u == t) {
        return rest;
    }
    i64 flow = 0;
    for (int e = cur[u]; e && rest > 0; e = nxt[e]) {
        cur[u] = e;
        int v = to[e];
        int lim = limit[e];
        if (dis[u] + 1 == dis[v] && lim > 0) {
            i64 k = dfs(v, min(rest, (i64)lim), t);
            flow += k;
            rest -= k;
            limit[e] -= k;
            limit[e ^ 1] += k;
        }
    }
    return flow;
}

i64 maxflow(int s, int t) {
    i64 ans = 0;
    bfs(s);
    while (dis[t] != n) {
        ans += dfs(s, INF, t);
        bfs(s);
    }
    return ans;
}

void dij(int s) {
    for (int v = 1; v <= V; ++v) dst[s][v] = -1;
    dst[s][s] = 0;
    priority_queue< pair<i64, int>, vector< pair<i64, int> >, greater< pair<i64, int> > > pq;
    pq.push(make_pair((i64)0, s));
    while (!pq.empty()) {
        pair<i64, int> p = pq.top();
        pq.pop();
        i64 d = p.first;
        int u = p.second;
        if (d != dst[s][u]) continue;
        for (int e = eh[u]; e; e = en[e]) {
            int v = et[e];
            i64 nd = d + ew[e];
            if (dst[s][v] == -1 || nd < dst[s][v]) {
                dst[s][v] = nd;
                pq.push(make_pair(nd, v));
            }
        }
    }
}

bool check(i64 T) {
    cntg = 1;
    n = 2 * V + 2;
    for (int i = 1; i <= n; ++i) head[i] = 0;
    int S = 1;
    int TT = 2 * V + 2;
    int b0 = V + 1;
    for (int s = 1; s <= V; ++s) {
        if (cnt[s] == 0) continue;
        int a = 1 + s;
        addEdge(S, a, cnt[s]);
        addEdge(a, S, 0);
        for (int v = 1; v <= V; ++v) {
            if (dst[s][v] != -1 && dst[s][v] <= T) {
                addEdge(a, b0 + v, 1);
                addEdge(b0 + v, a, 0);
            }
        }
    }
    for (int v = 1; v <= V; ++v) {
        addEdge(b0 + v, TT, 1);
        addEdge(TT, b0 + v, 0);
    }
    return maxflow(S, TT) >= (i64)K;
}

void solve() {
    cin >> V >> E >> N >> K;

    for (int v = 1; v <= V; ++v) cnt[v] = 0;
    for (int i = 0; i < N; ++i) {
        int s;
        cin >> s;
        cnt[s]++;
    }

    ecnt = 0;
    for (int v = 1; v <= V; ++v) eh[v] = 0;
    for (int i = 0; i < E; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        et[++ecnt] = v; ew[ecnt] = w; en[ecnt] = eh[u]; eh[u] = ecnt;
        et[++ecnt] = u; ew[ecnt] = w; en[ecnt] = eh[v]; eh[v] = ecnt;
    }

    if (K > min(N, V)) {
        cout << -1 << '\n';
        return;
    }

    for (int s = 1; s <= V; ++s) {
        if (cnt[s] > 0) dij(s);
    }

    i64 hi = 0;
    for (int s = 1; s <= V; ++s) {
        if (cnt[s] == 0) continue;
        for (int v = 1; v <= V; ++v) {
            if (dst[s][v] != -1 && dst[s][v] > hi) hi = dst[s][v];
        }
    }

    i64 lo = 0, ans = -1;
    while (lo <= hi) {
        i64 mid = (lo + hi) >> 1;
        if (check(mid)) {
            ans = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
typedef long long i64;

const int MAXN = 505;

int n, m;
bool has[MAXN][MAXN];
int mt[MAXN], vis[MAXN];
int cur;

bool dfs(int u) {
    for (int v = 1; v <= n; ++v) {
        if (v == cur) continue;
        if (!has[u][v]) continue;
        if (vis[v]) continue;
        vis[v] = 1;
        if (!mt[v] || dfs(mt[v])) {
            mt[v] = u;
            return true;
        }
    }
    return false;
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        int u, v;
        cin >> u >> v;
        has[u][v] = true;
    }
    int res = 1e9;
    for (int c = 1; c <= n; ++c) {
        int ans = 0;
        for (int i = 1; i <= n; ++i) {
            if (!has[i][c]) ++ans;
            if (!has[c][i]) ++ans;
        }
        if (!has[c][c]) --ans;
        cur = c;
        for (int i = 1; i <= n; ++i) mt[i] = 0;
        int cnt = 0;
        for (int i = 1; i <= n; ++i) {
            if (i == c) continue;
            for (int j = 1; j <= n; ++j) vis[j] = 0;
            cnt += dfs(i);
        }
        int l = 2 * n - 1 - ans;
        int del = m - l - cnt;
        ans += del;
        ans += n - 1 - cnt;
        if (ans < res) res = ans;
    }
    cout << res << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
