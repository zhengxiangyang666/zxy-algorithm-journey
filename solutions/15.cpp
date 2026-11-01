const int MAXN = 100005;
const int MAXM = 200005;
int head[MAXN], to[MAXM], nxt[MAXM], tot;
i64 w[MAXM];
void addEdge(int u, int v, i64 cost) {
    to[++tot] = v;
    w[tot] = cost;
    nxt[tot] = head[u];
    head[u] = tot;
}
vector<i64> dijkstra(int n, int start) {
    const i64 INF = 4e18;
    vector<i64> dist(n + 1, INF);
    priority_queue<pair<i64,int>, vector<pair<i64,int>>, greater<pair<i64,int>>> pq;
    dist[start] = 0;
    pq.push({0, start});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d != dist[u]) continue;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (dist[v] > d + w[e]) {
                dist[v] = d + w[e];
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}
