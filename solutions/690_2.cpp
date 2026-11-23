#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005;  
const int MAXM = 500005;  
int head[2 * MAXN], to[MAXM], nxt[MAXM], tot;
i64 w[MAXM];
void addEdge(int u, int v, i64 cost) {
    to[++tot] = v;
    w[tot] = cost;
    nxt[tot] = head[u];
    head[u] = tot;
}
void solve() {
    int n, m;
    cin >> n >> m;
    tot = 0;
    for (int i = 1; i <= 2 * n; ++i) head[i] = 0;
    for (int i = 1; i <= n; ++i) {
        addEdge(i, i + n, 0);
    }
    for (int i = 0; i < m; ++i) {
        int l, r;
        i64 k;
        cin >> l >> r >> k;
        addEdge(l, r, k);
        addEdge(r + n, l + n, k);
    }
    const i64 INF = (i64)4e18;
    vector<i64> dist(2 * n + 1, INF);
    vector<bool> vis(2 * n + 1, false);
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

    for (int i = n + 2; i <= 2 * n; ++i) {
        if (dist[i] == INF) cout << -1;
        else cout << dist[i];
        if (i < 2 * n) cout << ' ';
        else cout << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
