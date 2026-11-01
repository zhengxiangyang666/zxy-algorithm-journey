#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
const int MAXM = 4000005;
const i64 INF = (i64)4e18;

int head[MAXN * 2], to[MAXM], nxt[MAXM], tot;
i64 w[MAXM];

struct Node {
    i64 d;
    int u;
    bool operator>(const Node& other) const {
        return d > other.d;
    }
};

void addEdge(int u, int v, i64 cost) {
    to[++tot] = v;
    w[tot] = cost;
    nxt[tot] = head[u];
    head[u] = tot;
}
void dijkstra(int n, int start, vector<i64>& dist) {
    for (int i = 1; i <= n; ++i) dist[i] = INF;   
    priority_queue<Node, vector<Node>, greater<Node>> pq;
    dist[start] = 0;
    pq.push({ 0, start });
    while (!pq.empty()) {
        Node cur = pq.top(); pq.pop();
        i64 d = cur.d;
        int u = cur.u;
        if (d != dist[u]) continue;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (dist[v] > d + w[e]) {
                dist[v] = d + w[e];
                pq.push({ dist[v], v });
            }
        }
    }
}
void solve() {
    int n, m, h;
    cin >> n >> m >> h;
    vector<bool> hasHorse(n + 1, false);
    for (int i = 0; i < h; ++i) {
        int x;
        cin >> x;
        hasHorse[x] = true;
    }
    tot = 0;
    for (int i = 1; i <= 2 * n; ++i) head[i] = 0;
    for (int i = 1; i <= n; ++i) {
        if (hasHorse[i]) {
            addEdge(i, i + n, 0);
        }
    }
    for (int i = 0; i < m; ++i) {
        int u, v;
        i64 ww;
        cin >> u >> v >> ww;
        addEdge(u, v, ww);
        addEdge(v, u, ww);
        addEdge(u + n, v + n, ww / 2);
        addEdge(v + n, u + n, ww / 2);
    }
    int total = 2 * n;
    vector<i64> d1(total + 1), dn(total + 1);
    dijkstra(total, 1, d1);
    dijkstra(total, n, dn);

    i64 ans = INF;
    for (int v = 1; v <= n; ++v) {
        i64 t1 = min(d1[v], d1[v + n]);
        i64 t2 = min(dn[v], dn[v + n]);
        if (t1 >= INF || t2 >= INF) continue;
        ans = min(ans, max(t1, t2));
    }

    cout << (ans >= INF ? -1 : ans) << '\n';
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
