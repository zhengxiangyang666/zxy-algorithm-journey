#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
const int MAXK = 21;
const int MAX_NODES = MAXN * (MAXK + 1);
const int MAX_EDGES = 2 * (MAX_NODES + MAXN * MAXK);
const i64 INF = (i64)4e18;

int n, m, k;
int head[MAX_NODES], to[MAX_EDGES], nxt[MAX_EDGES], tot;
i64 w[MAX_EDGES];
i64 dist[MAX_NODES];
bool vis[MAX_NODES];

void addEdge(int u, int v, i64 cost) {
    to[++tot] = v;
    w[tot] = cost;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dijkstra() {
    int totalNodes = n * (k + 1);
    fill(dist, dist + totalNodes + 1, INF);
    fill(vis, vis + totalNodes + 1, false);

    priority_queue<pair<i64, int>, vector<pair<i64, int>>, greater<pair<i64, int>>> pq;
    dist[1] = 0;
    pq.push({0, 1});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (vis[u]) continue;
        vis[u] = true;

        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (dist[v] > d + w[e]) {
                dist[v] = d + w[e];
                pq.push({dist[v], v});
            }
        }
    }
}

void solve() {
    cin >> n >> m >> k;

    tot = 0;
    int totalNodes = n * (k + 1);
    for (int i = 1; i <= totalNodes; ++i) head[i] = 0;

    for (int i = 1; i < n; ++i) {
        int u, v;
        i64 ww;
        cin >> u >> v >> ww;
        for (int c = 0; c <= k; ++c) {
            addEdge(u + c * n, v + c * n, ww);
            addEdge(v + c * n, u + c * n, ww);
        }
    }

    for (int i = 1; i <= m; ++i) {
        int pi, qi;
        cin >> pi >> qi;
        for (int j = 0; j < k; ++j) {
            addEdge(pi + j * n, qi + (j + 1) * n, 0);
            addEdge(qi + j * n, pi + (j + 1) * n, 0);
        }
    }

    dijkstra();

    for (int i = 1; i <= n; ++i) {
        i64 ans = INF;
        for (int c = 0; c <= k; ++c) {
            ans = min(ans, dist[i + c * n]);
        }
        if (ans == INF) cout << -1;
        else cout << ans;
        if (i < n) cout << ' ';
    }
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
