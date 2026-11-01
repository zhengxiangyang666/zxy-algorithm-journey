#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 300005;
const int MAXM = MAXN << 1;

int n, m, k;
int head[MAXN], to[MAXM], nxt[MAXM], w[MAXM], eid[MAXM], tot;
i64 dis[MAXN];
bool vis[MAXN];

struct Node {
    int to, id;
    i64 dist;
};

struct cmp {
    bool operator()(const Node& a, const Node& b) const {
        return a.dist > b.dist;   
    }
};

void addEdge(int u, int v, int cost, int id) {
    to[++tot] = v;
    w[tot] = cost;
    eid[tot] = id;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dijkstra() {
    fill(dis, dis + n + 1, (i64)4e18);
    fill(vis, vis + n + 1, false);
    priority_queue<Node, vector<Node>, cmp> pq;
    dis[1] = 0;
    pq.push({ 1, 0, 0 });

    while (!pq.empty()) {
        Node cur = pq.top(); pq.pop();
        int u = cur.to;
        int pre = cur.id;
        if (vis[u]) continue;
        vis[u] = true;

        if (pre > 0 && k > 0) {
            --k;
            cout << pre << ' ';
            if (k == 0) return;
        }

        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            int cost = w[e];
            if (dis[v] > dis[u] + cost) {
                dis[v] = dis[u] + cost;
                pq.push({ v, eid[e], dis[v] });
            }
        }
    }
}

void solve() {
    cin >> n >> m >> k;
    k = min(k, n - 1);
    cout << k << '\n';

    for (int i = 1; i <= m; ++i) {
        int u, v, cost;
        cin >> u >> v >> cost;
        addEdge(u, v, cost, i);
        addEdge(v, u, cost, i);
    }

    dijkstra();
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
