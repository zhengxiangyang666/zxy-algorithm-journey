#include <bits/stdc++.h>
using namespace std;

const int MAXN = 500005;
const int INF = 1e9;

int n, m;
vector<int> g[MAXN], rg[MAXN];
int d[MAXN], low[MAXN], f[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        rg[v].push_back(u);
    }

    // 反图 BFS 求 d
    for (int i = 1; i <= n; ++i) d[i] = INF;
    d[1] = 0;
    queue<int> q;
    q.push(1);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : rg[u])
            if (d[v] == INF) {
                d[v] = d[u] + 1;
                q.push(v);
            }
    }

    // low[u]：u 的平/下坡出边落点里最小的 d
    for (int u = 1; u <= n; ++u) {
        low[u] = INF;
        for (int v : g[u])
            if (d[u] >= d[v]) low[u] = min(low[u], d[v]);
    }

    // f 按 d 从大到小合并
    for (int u = 1; u <= n; ++u) f[u] = low[u];
    vector<int> ord(n);
    for (int i = 0; i < n; ++i) ord[i] = i + 1;
    sort(ord.begin(), ord.end(), [](int a, int b) { return d[a] > d[b]; });
    for (int u : ord)
        for (int v : g[u])
            if (d[u] < d[v]) f[u] = min(f[u], f[v]);

    for (int s = 1; s <= n; ++s)
        cout << min(d[s], f[s]) << " \n"[s == n];
    return 0;
}
