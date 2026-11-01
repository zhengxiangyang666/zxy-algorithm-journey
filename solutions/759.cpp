#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;
const int M = 4e5 + 5;

int head[N], to[M], nxt[M], edgeCnt;
int dep[N], fa[N], ans[N];
int n, cur1, cur2;

void addEdge(int u, int v) {
    to[++edgeCnt] = v;
    nxt[edgeCnt] = head[u];
    head[u] = edgeCnt;
}

void bfs() {
    queue<int> q;
    q.push(1);
    dep[1] = 1;
    fa[1] = 0;
    cur1 = 0;
    cur2 = 2 * n + 2;
    int last = -1;

    while (!q.empty()) {
        int u = q.front(); q.pop();
        last = u;

        if (dep[u] & 1) {       // 奇数层
            cur1 += 2;
            ans[u] = cur1;
        } else {                // 偶数层
            cur2 -= 2;
            ans[u] = cur2;
        }

        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == fa[u]) continue;
            fa[v] = u;
            dep[v] = dep[u] + 1;
            q.push(v);
        }
    }

    // 修正最后一条边
    int p = fa[last];
    if (abs(ans[last] - ans[p]) == 2) {
        if (dep[last] & 1) ans[last]++;
        else ans[last]--;
    }
}

void solve() {
    cin >> n;
    // 清空图
    for (int i = 1; i <= n; i++) head[i] = 0;
    edgeCnt = 0;

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }

    bfs();

    for (int i = 1; i <= n; i++) {
        cout << ans[i] << " \n"[i == n];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
