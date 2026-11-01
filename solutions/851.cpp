#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 305;
const int MAXM = 1000005;

int n, m;
i64 C;
i64 val[MAXN];
int dist[MAXN];
int head[MAXN], to[MAXM], nxt[MAXM], tot;

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

bool cmpDist(int x, int y) {
    return dist[x] < dist[y];
}

void solve() {
    cin >> n >> m >> C;
    for (int i = 1; i <= n; ++i) cin >> val[i];

    tot = 0;
    for (int i = 1; i <= n; ++i) head[i] = 0;

    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
    }

    for (int i = 1; i <= n; ++i) dist[i] = -1;
    queue<int> q;
    dist[1] = 0;
    q.push(1);

    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    if (dist[n] == -1) {
        cout << 0 << endl;
        return;
    }

    vector<int> a(n);
    iota(a.begin(), a.end(), 1);
    sort(a.begin(), a.end(), cmpDist);

    vector<map<i64, i64>> dp(n + 1);
    dp[1][val[1]] = 1;

    for (int u : a) {
        if (dist[u] == -1) continue;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (dist[v] == dist[u] + 1) {
                for (auto &pr : dp[u]) {
                    i64 nxtCost = pr.first + val[v];
                    if (nxtCost <= C) {
                        dp[v][nxtCost] += pr.second;
                    }
                }
            }
        }
    }

    i64 ans = 0;
    for (auto &pr : dp[n]) ans += pr.second;
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

using i64 = long long;
using u64 = unsigned long long;   // 用于路径计数，自动对 2^64 取模

const int MAXN = 305;
const int MAXM = 1000005;

int n, m;
i64 C;
i64 val[MAXN];
int dist[MAXN];
int indeg[MAXN];                  // 最短路子图中的入度
int head[MAXN], to[MAXM], nxt[MAXM], tot;

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void solve() {
    cin >> n >> m >> C;
    for (int i = 1; i <= n; ++i) cin >> val[i];

    tot = 0;
    for (int i = 1; i <= n; ++i) head[i] = 0;

    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
    }

    // ---------- 1. BFS 求最短距离 ----------
    for (int i = 1; i <= n; ++i) dist[i] = -1;
    queue<int> q;
    dist[1] = 0;
    q.push(1);

    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    if (dist[n] == -1) {
        cout << 0 << '\n';
        return;
    }

    // ---------- 2. 统计最短路子图中的入度 ----------
    for (int i = 1; i <= n; ++i) indeg[i] = 0;
    for (int u = 1; u <= n; ++u) {
        if (dist[u] == -1) continue;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (dist[v] == dist[u] + 1) {
                indeg[v]++;
            }
        }
    }

    // ---------- 3. 拓扑排序 + DP ----------
    vector<map<i64, u64>> dp(n + 1);
    dp[1][val[1]] = 1;            // 起点 1 的初始花费

    queue<int> topoQ;
    for (int i = 1; i <= n; ++i) {
        if (dist[i] != -1 && indeg[i] == 0) {
            topoQ.push(i);
        }
    }

    while (!topoQ.empty()) {
        int u = topoQ.front();
        topoQ.pop();

        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (dist[v] == dist[u] + 1) {
                // 用 dp[u] 更新 dp[v]
                for (auto &pr : dp[u]) {
                    i64 nxtCost = pr.first + val[v];
                    if (nxtCost <= C) {
                        dp[v][nxtCost] += pr.second;
                    }
                }
                // 拓扑入度减一
                if (--indeg[v] == 0) {
                    topoQ.push(v);
                }
            }
        }
    }

    // ---------- 4. 统计答案 ----------
    u64 ans = 0;
    for (auto &pr : dp[n]) {
        ans += pr.second;
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
