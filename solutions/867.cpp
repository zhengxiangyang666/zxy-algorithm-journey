#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 505;
const int MAXM = 200005;
const i64 INF = (i64)4e18;

struct Edge {
    int u, v;
    i64 w;
};

int n, m;
Edge e[MAXM];
i64 g[MAXN][MAXN];

void solve() {
    cin >> n >> m;

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (i == j) g[i][j] = 0;
            else g[i][j] = INF;
        }
    }

    for (int i = 1; i <= m; ++i) {
        cin >> e[i].u >> e[i].v >> e[i].w;
        g[e[i].u][e[i].v] = g[e[i].v][e[i].u] = 1;
    }

    for (int k = 1; k <= n; ++k) {
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (g[i][k] + g[k][j] < g[i][j]) {
                    g[i][j] = g[i][k] + g[k][j];
                }
            }
        }
    }

    i64 ans = INF;

    for (int i = 1; i <= m; ++i) {
        int u = e[i].u, v = e[i].v;
        i64 now = min(g[1][u] + g[v][n], g[1][v] + g[u][n]);
        for (int j = 1; j <= n; ++j) {
            now = min(now, g[u][j] + 1 + g[1][j] + g[j][n]);
            now = min(now, g[v][j] + 1 + g[1][j] + g[j][n]);
        }
        ans = min(ans, e[i].w * (now + 1));
    }

    cout << ans << endl;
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

