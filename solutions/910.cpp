#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MAXM = 400005;                 // 无向边拆成两条有向边，2*m
const i64 INF = (i64)0x3f3f3f3f3f3f3f3f;

int n, m;
int head[MAXN], nxt[MAXM], to[MAXM], wt[MAXM], ec;
i64 dist[MAXN][51];                      // 第二维 = 欠账，边权 ≤ 50 所以开 51

void addEdge(int u, int v, int w) {
    to[++ec] = v;
    wt[ec] = w;
    nxt[ec] = head[u];
    head[u] = ec;
}

void solve() {
    cin >> n >> m;
    ec = 0;
    for (int i = 1; i <= n; ++i) head[i] = -1;

    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        addEdge(u, v, w);                // 无向边，双向加
        addEdge(v, u, w);
    }

    memset(dist, 0x3f, sizeof(dist));
    dist[1][0] = 0;                      // 起点：不欠账，花费 0
    priority_queue<pair<i64, pair<int, int>>, vector<pair<i64, pair<int, int>>>, greater<>> pq;
    pq.push({0, {1, 0}});

    while (!pq.empty()) {
        auto cur = pq.top();
        pq.pop();
        i64 d0 = cur.first;
        int ver = cur.second.first, d = cur.second.second;
        if (d0 != dist[ver][d]) continue;            // 过期状态

        for (int e = head[ver]; e != -1; e = nxt[e]) {
            int v = to[e], w = wt[e];
            if (d > 0) {                             // 第二条边：还钱
                i64 nd = d0 + (i64)(d + w) * (d + w);
                if (nd < dist[v][0]) {
                    dist[v][0] = nd;
                    pq.push({nd, {v, 0}});
                }
            } else {                                 // 第一条边：记账、不花钱
                if (d0 < dist[v][w]) {
                    dist[v][w] = d0;
                    pq.push({d0, {v, w}});
                }
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        if (dist[i][0] >= INF) cout << -1;
        else cout << dist[i][0];
        cout << (i == n ? '\n' : ' ');
    }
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
