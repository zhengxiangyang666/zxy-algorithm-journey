#include <bits/stdc++.h>
using namespace std;

const int MAXN = 40005;
const int MAXM = 400005;

int head[MAXN], to[MAXM], nxt[MAXM], tot;
int match[MAXN], vis[MAXN], tag;
int dx[8] = {1, 1, 2, 2, -1, -1, -2, -2};
int dy[8] = {2, -2, 1, -1, 2, -2, 1, -1};
bool bad[205][205];
int n, m, ans;

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

bool dfs(int u) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v] == tag) continue;
        vis[v] = tag;
        if (!match[v] || dfs(match[v])) {
            match[v] = u;
            return true;
        }
    }
    return false;
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        int x, y;
        cin >> x >> y;
        bad[x][y] = true;
    }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) {
            if (bad[i][j] || (i + j) % 2) continue;
            for (int d = 0; d < 8; ++d) {
                int x = i + dx[d], y = j + dy[d];
                if (x < 1 || y < 1 || x > n || y > n || bad[x][y]) continue;
                addEdge((i - 1) * n + j, (x - 1) * n + y);
            }
        }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j) {
            if (bad[i][j] || (i + j) % 2) continue;
            ++tag;
            if (dfs((i - 1) * n + j)) ++ans;
        }
    cout << (long long)n * n - m - ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}
