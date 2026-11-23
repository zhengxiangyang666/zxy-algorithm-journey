#include <bits/stdc++.h>
using namespace std;
const int MAXN = 2505;
const int MAXM = 20005;
int head[MAXN], to[MAXM], nxt[MAXM], tot;
int id[55][55], matchR[MAXN];
bool vis[MAXN];
int n, m, rr, cc, vn;

void addEdge(int u, int v) { to[++tot] = v; nxt[tot] = head[u]; head[u] = tot; }

bool dfs(int u) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v]) continue;
        vis[v] = true;
        if (!matchR[v] || dfs(matchR[v])) { matchR[v] = u; return true; }
    }
    return false;
}

void solve() {
    cin >> n >> m >> rr >> cc;
    for (int i = 1; i <= n; ++i) {
        string s; cin >> s;
        for (int j = 1; j <= m; ++j) if (s[j - 1] == '.') id[i][j] = ++vn;
    }
    int dr[4] = {rr, rr, cc, cc}, dc[4] = {cc, -cc, rr, -rr};
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j) {
            if (!id[i][j]) continue;
            for (int t = 0; t < 4; ++t) {
                int x = i + dr[t], y = j + dc[t];
                if (x >= 1 && x <= n && y >= 1 && y <= m && id[x][y]) addEdge(id[i][j], id[x][y]);
            }
        }
    int nu = 0;
    for (int i = 1; i <= vn; ++i) { memset(vis, 0, sizeof(vis)); if (dfs(i)) ++nu; }
    cout << vn - nu << '\n';
}

int main() { ios::sync_with_stdio(false); cin.tie(nullptr); solve(); return 0; }
