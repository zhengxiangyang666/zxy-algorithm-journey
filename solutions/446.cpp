#include <bits/stdc++.h>
using namespace std;

const int N = 200005;

int n, a, b;
vector<int> G[N];
int dfn[N], parent[N], cntd;
bool on_cycle[N];

void dfs(int u) {
    dfn[u] = ++cntd;
    for (int v : G[u]) {
        if (v == parent[u]) continue;
        if (!dfn[v]) {
            parent[v] = u;
            dfs(v);
        } else if (dfn[u] < dfn[v]) {
            // 发现环，标记从 v 到 u 的路径
            int cur = v;
            while (cur != u) {
                on_cycle[cur] = true;
                cur = parent[cur];
            }
            on_cycle[u] = true;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T; cin >> T;
    while (T--) {
        cin >> n >> a >> b;
        for (int i = 1; i <= n; ++i) G[i].clear();
        for (int i = 0; i < n; ++i) {
            int u, v; cin >> u >> v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        // 清零
        for (int i = 1; i <= n; ++i) dfn[i] = parent[i] = 0, on_cycle[i] = false;
        cntd = 0;
        dfs(1);

        if (a == b) { cout << "NO\n"; continue; }
        if (on_cycle[b]) { cout << "YES\n"; continue; }

        // BFS 从 b 找入口
        vector<int> distB(n+1, -1);
        queue<int> q;
        distB[b] = 0;
        q.push(b);
        int entry = -1, db = -1;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            if (on_cycle[u]) {
                entry = u;
                db = distB[u];
                break;
            }
            for (int v : G[u]) {
                if (distB[v] == -1) {
                    distB[v] = distB[u] + 1;
                    q.push(v);
                }
            }
        }

        // BFS 从 entry 求到 a 的距离
        vector<int> distA(n+1, -1);
        distA[entry] = 0;
        q = queue<int>();
        q.push(entry);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : G[u]) {
                if (distA[v] == -1) {
                    distA[v] = distA[u] + 1;
                    q.push(v);
                }
            }
        }
        int da = distA[a];
        if (db < da) cout << "YES\n";
        else cout << "NO\n";
    }
    return 0;
}
