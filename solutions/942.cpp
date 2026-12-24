#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 605;

int n, m, Q;
i64 x, y, z;
i64 u[MAXN * MAXN], v[MAXN * MAXN], w[MAXN * MAXN];
i64 f[MAXN][MAXN], dis[MAXN][MAXN];

void floyd() {
    for (int i = 1; i <= n; ++i) {
        dis[i][i] = 0;
    }
    for (int k = 1; k <= n; ++k) {
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= n; ++j) {
                dis[i][j] = min(dis[i][j], dis[i][k] + dis[k][j]);
            }
        }
    }
}

void solve() {
    memset(dis, 0x3f, sizeof(dis));

    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        cin >> u[i] >> v[i] >> w[i];
        dis[u[i]][v[i]] = dis[v[i]][u[i]] = w[i];
    }

    floyd();

    cin >> Q;
    while (Q--) {
        cin >> x >> y >> z;
        for (int i = 1; i <= n; ++i) {
            f[x][i] = max(f[x][i], z - dis[y][i]);
            f[y][i] = max(f[y][i], z - dis[x][i]);
        }
    }

    int ans = 0;
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (dis[j][u[i]] + w[i] <= f[j][v[i]]) {
                ++ans;
                break;
            }
        }
    }

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

优化的版本#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
using i64 = long long;
const i64 INF = (i64)1e17;
const i64 NEG = -(i64)1e17;
const int N = 605, M = 180005;
i64 dis[N][N], f[N][N];
struct P {
    int u, v;
    i64 w;
} e[M];
void solve() {
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) dis[i][j] = INF;
        dis[i][i] = 0;
    }
    for (int i = 1; i <= m; i++) {
        cin >> e[i].u >> e[i].v >> e[i].w;
        dis[e[i].u][e[i].v] = min(dis[e[i].u][e[i].v], e[i].w);
        dis[e[i].v][e[i].u] = min(dis[e[i].v][e[i].u], e[i].w);
    }
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++) {
            i64 d = dis[i][k];
            if (d == INF) continue;
            for (int j = 1; j <= n; j++)
                if (d + dis[k][j] < dis[i][j]) dis[i][j] = d + dis[k][j];
        }

    for (int x = 1; x <= n; x++)
        for (int v = 1; v <= n; v++) f[x][v] = NEG;

    int q;
    cin >> q;
    while (q--) {
        int x, y;
        i64 l;
        cin >> x >> y >> l;
        for (int v = 1; v <= n; v++)
            if (dis[v][y] != INF) f[x][v] = max(f[x][v], l - dis[v][y]);
    }

    int ans = 0;
    for (int i = 1; i <= m; i++) {
        int u = e[i].u, v = e[i].v;
        i64 w = e[i].w;
        for (int x = 1; x <= n; x++) {
            if (dis[x][u] != INF && dis[x][u] + w <= f[x][v]) { ans++; break; }
            if (dis[x][v] != INF && dis[x][v] + w <= f[x][u]) { ans++; break; }
        }
    }
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
