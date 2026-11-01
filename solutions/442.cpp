#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;
int head[N], to[N * 2], nxt[N * 2], cnt;
int dist[N];

void add_edge(int u, int v) {
    to[++cnt] = v;
    nxt[cnt] = head[u];
    head[u] = cnt;
}

void dfs(int u, int p) {
    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i];
        if (v == p) continue;
        dist[v] = dist[u] + 1;
        dfs(v, u);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        // 初始化
        cnt = 0;
        for (int i = 1; i <= n; ++i) head[i] = 0;
        vector<int> marked(k);
        for (int i = 0; i < k; ++i) cin >> marked[i];
        for (int i = 1; i < n; ++i) {
            int u, v;
            cin >> u >> v;
            add_edge(u, v);
            add_edge(v, u);
        }

        if (k == 1) {
            cout << "0\n";
            continue;
        }

        // 第一次 DFS：从任意标记节点出发
        int start = marked[0];
        dist[start] = 0;
        dfs(start, -1);
        int u = start;
        for (int x : marked) {
            if (dist[x] > dist[u]) u = x;
        }

        // 第二次 DFS：从 u 出发
        dist[u] = 0;
        dfs(u, -1);
        int v = u;
        for (int x : marked) {
            if (dist[x] > dist[v]) v = x;
        }

        int diam = dist[v];
        int ans = (diam + 1) / 2;
        cout << ans << '\n';
    }
    return 0;
}
