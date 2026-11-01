#include <bits/stdc++.h>
using namespace std;
const int MAXN = 200005;
const int INF = 1e9;
int n, m, k, d;
int head[MAXN], to[MAXN << 2], nxt[MAXN << 2], tot;
int pos[MAXN];
int danger[MAXN][2];
int from[MAXN][2];
int vis[MAXN][2];
struct Node {
    int id, dist;
};
void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}
void solve() {
    cin >> n >> m >> d;
    for (int i = 1; i <= n; i++) {
        head[i] = 0;
        danger[i][0] = danger[i][1] = INF;
        vis[i][0] = vis[i][1] = 0;
        from[i][0] = from[i][1] = 0;
    }
    tot = 0;
    for (int i = 1, u, v; i <= m; i++) {
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }
    cin >> k;
    queue<Node> q;
    for (int i = 1; i <= k; i++) {
        cin >> pos[i];
        danger[pos[i]][0] = 0;
        q.push({pos[i], 0});
    }
    while (!q.empty()) {
        Node cur = q.front();
        q.pop();
        int u = cur.id, dist = cur.dist;
        for (int i = head[u]; i; i = nxt[i]) {
            int v = to[i];
            int ndist = dist + 1;
            if (ndist <= d && danger[v][ndist % 2] > ndist) {
                danger[v][ndist % 2] = ndist;
                q.push({v, ndist});
            }
        }
    }
    q.push({1, 0});
    vis[1][0] = 1;
    int endParity = -1;
    while (!q.empty()) {
        Node cur = q.front();
        q.pop();
        int u = cur.id, dist = cur.dist;
        if (u == n) {
            endParity = dist % 2;
            vector<int> ans;
            int now = n, p = endParity;
            while (now) {
                ans.push_back(now);
                int fa = from[now][p];
                p ^= 1;
                now = fa;
            }
            reverse(ans.begin(), ans.end());
            cout << (int)ans.size() - 1 << '\n';
            for (int i = 0; i < (int)ans.size(); i++) {
                cout << ans[i] << " \n"[i + 1 == (int)ans.size()];
            }
            return;
        }
        for (int i = head[u]; i; i = nxt[i]) {
            int v = to[i];
            int ndist = dist + 1;
            int t = ndist % 2;
            if (!vis[v][t] && danger[v][t] > ndist) {
                vis[v][t] = 1;
                from[v][t] = u;
                q.push({v, ndist});
            }
        }
    }
    cout << -1 << '\n';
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
