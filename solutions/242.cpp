#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200010;  // 根据题目可能的 n 上限调整，这里开大一点
const int MAXM = MAXN;    // 边数最多 n-1，但为了安全开两倍

int head[MAXN], to[MAXM], nxt[MAXM], edge_cnt;
int indeg[MAXN];

void init(int n) {
    edge_cnt = 0;
    for (int i = 1; i <= n; ++i) {
        head[i] = -1;
        indeg[i] = 0;
    }
}

void add_edge(int u, int v) {
    to[edge_cnt] = v;
    nxt[edge_cnt] = head[u];
    head[u] = edge_cnt++;
}

void solve() {
    int n;
    cin >> n;
    
    init(n);
    
    for (int i = 0; i < n - 1; ++i) {
        int u, v, x, y;
        cin >> u >> v >> x >> y;
        if (x > y) {
            // 要求 p[u] > p[v] → v 必须排在 u 前面
            add_edge(v, u);
            indeg[u]++;
        } else if (x < y) {
            // 要求 p[u] < p[v] → u 必须排在 v 前面
            add_edge(u, v);
            indeg[v]++;
        }
        // x == y 时无约束
    }
    
    // 拓扑排序
    queue<int> q;
    for (int i = 1; i <= n; ++i) {
        if (indeg[i] == 0) q.push(i);
    }
    
    vector<int> order;
    order.reserve(n);
    
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (--indeg[v] == 0) {
                q.push(v);
            }
        }
    }
    
    vector<int> p(n + 1);
    for (int i = 0; i < n; ++i) {
        p[order[i]] = i + 1;
    }
    for (int i = 1; i <= n; ++i) {
        cout << p[i] << " \n"[i == n];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
