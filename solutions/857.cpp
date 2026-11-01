#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int INF = 0x3f3f3f3f;

int n, m, p, b;
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], tot;
int val[MAXN];      // 奖励点标记
int pos[MAXN];      // 棋子所在位置
int dist[MAXN];     // 从 1 出发经过奖励点的最短路
int cnt[MAXN];      // 每个棋子能提供的额外操作数

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

int findRed(int x) {
    for (int e = head[x]; e; e = nxt[e]) {
        int y = to[e];
        if (val[y]) return 1;
    }
    return 0;
}

int calc(int x) {
    int res = 0;
    if (val[x]) {
        res = findRed(x) ? INF : 0;
    } else {
        for (int e = head[x]; e; e = nxt[e]) {
            int y = to[e];
            if (val[y]) {
                if (findRed(y)) res = INF;
                else res = max(res, 1);
            }
        }
    }
    return res;
}

void bfs() {
    for (int i = 1; i <= n; ++i) dist[i] = INF;
    queue<int> q;
    dist[1] = 0;
    q.push(1);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (u == 1 || val[u]) {
            for (int e = head[u]; e; e = nxt[e]) {
                int v = to[e];
                if (dist[u] + 1 < dist[v]) {
                    dist[v] = dist[u] + 1;
                    q.push(v);
                }
            }
        }
    }
}

void solve() {
    cin >> n >> m >> p >> b;

    for (int i = 1; i <= n; ++i) {
        head[i] = val[i] = pos[i] = cnt[i] = 0;
    }
    tot = 0;

    for (int i = 1; i <= p; ++i) {
        int x;
        cin >> x;
        pos[i] = x;
    }

    for (int i = 1; i <= b; ++i) {
        int x;
        cin >> x;
        val[x] = 1;
    }

    for (int i = 1; i <= m; ++i) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }

    bfs();

    int sumExtra = 0;
    for (int i = 1; i <= p; ++i) {
        cnt[i] = calc(pos[i]);
        sumExtra += cnt[i];
    }

    bool ok = false;
    for (int i = 1; i <= p; ++i) {
        int x = pos[i];
        if (dist[x] < INF) {
            int need = dist[x] - 1;
            int have = sumExtra - cnt[i];
            if (have >= need) {
                ok = true;
                break;
            }
        }
    }

    cout << (ok ? "YES" : "NO") << endl;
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
