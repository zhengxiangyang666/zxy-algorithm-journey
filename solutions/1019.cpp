#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 5005;
const i64 INF = (i64)4e18, MOD = 1000000007;

struct Node {
    i64 x, y;
    i64 operator*(const Node& o) const { return x * o.x + y * o.y; }
    //大于0说明在下面
    i64 operator^(const Node& o) const { return x * o.y - y * o.x; }
    Node operator+(const Node& o) const { return {x + o.x, y + o.y}; }
    Node operator-(const Node& o) const { return {x - o.x, y - o.y}; }
};

int n, m, ecnt;
int head[MAXN], to[2 * MAXN], nxt[2 * MAXN], w[2 * MAXN];
bool vis[MAXN];
i64 dp[MAXN][MAXN];
int cnt[MAXN][MAXN];

void add(int u, int v, int ww) {
    to[++ecnt] = v; w[ecnt] = ww; nxt[ecnt] = head[u]; head[u] = ecnt;
    to[++ecnt] = u; w[ecnt] = ww; nxt[ecnt] = head[v]; head[v] = ecnt;
}

void dfs(int u, int e, i64 s) {
    if (s > dp[u][e]) return;
    dp[u][e] = s;
    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i], ne = e + 1;
        i64 t = s + w[i];
        if (t < dp[v][ne]) { dp[v][ne] = t; cnt[v][ne] = 1; }
        else if (t == dp[v][ne] && ++cnt[v][ne] == MOD) cnt[v][ne] = 0;
        if (v == n || vis[v]) continue;
        vis[v] = 1;
        dfs(v, ne, t);
        vis[v] = 0;
    }
}

void solve() {
    cin >> n >> m;
    ecnt = 0;
    fill(head, head + n + 1, 0);
    for (int i = 0; i < m; i++) {
        int u, v, ww; cin >> u >> v >> ww;
        add(u, v, ww);
    }
    for (int u = 1; u <= n; u++) {
        fill(dp[u], dp[u] + n + 1, INF);
        fill(cnt[u], cnt[u] + n + 1, 0);
    }
    fill(vis, vis + n + 1, false);
    vis[1] = 1;
    dfs(1, 0, 0);

    Node p[MAXN]; int tot = 0;
    i64 mn = INF;
    for (int e = 1; e <= n; e++) {
        if (dp[n][e] >= INF) continue;
        p[tot++] = Node{(i64)e, dp[n][e]};
        mn = min(mn, dp[n][e]);
    }
    i64 ans = 0;
    for (int i = 0; i < tot; i++)
        if (p[i].y == mn) ans += cnt[n][(int)p[i].x];
    Node st[MAXN]; int top = 0;
    for (int i = 0; i < tot; i++) {
        Node q = p[i];
        if (top && q.y >= st[top - 1].y) continue;
        while (top >= 2 && ((st[top - 1] - st[top - 2]) ^ (q - st[top - 2])) < 0) top--;
        st[top++] = q;
    }
    for (int i = 0; i < top; i++)
        if (st[i].y > mn) ans += cnt[n][(int)st[i].x];
    cout << ans % MOD << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
