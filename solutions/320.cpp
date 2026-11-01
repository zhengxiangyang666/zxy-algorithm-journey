#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;
const int M = 2 * N;   // 无向边，每条边存两次

int head[N], to[M], nxt[M], edge_cnt;
int deg[N];

void add_edge(int u, int v) {
    to[edge_cnt] = v;
    nxt[edge_cnt] = head[u];
    head[u] = edge_cnt++;
}

void solve() {
    int n;
    cin >> n;

    // 初始化
    edge_cnt = 0;
    for (int i = 0; i < n; ++i) {
        head[i] = -1;
        deg[i] = 0;
    }

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        deg[u]++;
        deg[v]++;
        add_edge(u, v);
        add_edge(v, u);
    }

    if (n == 2) {
        cout << "0\n";
        return;
    }

    multiset<int> ms;
    for (int i = 0; i < n; ++i) ms.insert(deg[i]);

    int ans = 0;

    for (int v = 0; v < n; ++v) {
        // 暂时删掉 v 和它的所有邻居
        ms.erase(ms.find(deg[v]));
        for (int e = head[v]; e != -1; e = nxt[e]) {
            int u = to[e];
            ms.erase(ms.find(deg[u]));
        }

        // 情况1：第二个顶点与 v 不相邻 -> 取 ms 中的最大值
        if (!ms.empty()) {
            int mx = *ms.rbegin();
            ans = max(ans, deg[v] + mx - 1);
        }

        // 情况2：第二个顶点是 v 的邻居
        for (int e = head[v]; e != -1; e = nxt[e]) {
            int u = to[e];
            ans = max(ans, deg[v] + deg[u] - 2);
        }

        // 恢复
        ms.insert(deg[v]);
        for (int e = head[v]; e != -1; e = nxt[e]) {
            int u = to[e];
            ms.insert(deg[u]);
        }
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
