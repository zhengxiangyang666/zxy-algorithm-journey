#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 100005;
const int LOG = 20;
int head[MAXN], to[MAXN * 2], nxt[MAXN * 2], tot;
int up[MAXN][LOG];
int dep[MAXN], sz[MAXN], dfn[MAXN], d;
int diff[MAXN];
vector<pair<int, int>> a;
int n, m;
void add_edge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}
void dfs(int u, int fa) {
    up[u][0] = fa;
    dfn[u] = ++d;
    sz[u] = 1;
    for (int j = 1; j < LOG; ++j) {
        if (up[u][j - 1] != 0)
            up[u][j] = up[up[u][j - 1]][j - 1];
        else
            up[u][j] = 0;
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        dep[v] = dep[u] + 1;
        dfs(v, u);
        sz[u] += sz[v];
    }
}
int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    for (int p = LOG - 1; p >= 0; --p) {
        if (dep[up[a][p]] >= dep[b]) {
            a = up[a][p];
        }
    }
    if (a == b) return a;
    for (int p = LOG - 1; p >= 0; --p) {
        if (up[a][p] != up[b][p]) {
            a = up[a][p];
            b = up[b][p];
        }
    }
    return up[a][0];
}
int getdist(int x, int y) {
    return dep[x] + dep[y] - 2 * dep[lca(x, y)];
}
int jump(int x, int k) {
    for (int p = 0; k > 0; ++p, k >>= 1) {
        if (k & 1) x = up[x][p];
    }
    return x;
}
int get(int x, int y, int step) {
    int f = lca(x, y);
    int dx = dep[x] - dep[f];
    if (step <= dx) {
        return jump(x, step);
    }
    else {
        int rem = step - dx;
        int dy = dep[y] - dep[f];
        return jump(y, dy - rem);
    }
}
bool check(int mid) {
    for (int i = 1; i <= n + 1; ++i) diff[i] = 0;
    for (auto& pr : a) {
        int x = pr.first, y = pr.second;
        int D = getdist(x, y);
        if (D > 2 * mid) return false;
        int L = max(0, D - mid);
        int R = min(D, mid);
        if (L > R) return false;
        int pL = get(x, y, L);
        //正常跳
        if (dfn[pL] <= dfn[x] && dfn[x] < dfn[pL] + sz[pL]) {
            int v = jump(x, dep[x] - dep[pL] - 1);
            diff[dfn[v]] += 1;
            diff[dfn[v] + sz[v]] -= 1;
        }
        else {//跳过lca了
            diff[dfn[1]] += 1;
            diff[dfn[1] + sz[1]] -= 1;
            diff[dfn[pL]] -= 1;
            diff[dfn[pL] + sz[pL]] += 1;
        }
        int pR = get(x, y, R);
        if (dfn[pR] <= dfn[y] && dfn[y] < dfn[pR] + sz[pR]) {
            int v = jump(y, dep[y] - dep[pR] - 1);
            diff[dfn[v]] += 1;
            diff[dfn[v] + sz[v]] -= 1;
        }
        else {
            diff[dfn[1]] += 1;
            diff[dfn[1] + sz[1]] -= 1;
            diff[dfn[pR]] -= 1;
            diff[dfn[pR] + sz[pR]] += 1;
        }
    }
    int cur = 0;
    for (int i = 1; i <= n; ++i) {
        cur += diff[i];
        if (cur == 0) return true;
    }
    return false;
}
void solve() {
    cin >> n >> m;
    tot = 0;
    d = 0;
    for (int i = 1; i <= n; ++i) head[i] = 0;
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        add_edge(u, v);
        add_edge(v, u);
    }
    a.resize(m);
    for (int i = 0; i < m; ++i) {
        cin >> a[i].first >> a[i].second;
    }
    dep[0] = 0;
    dfs(1, 0);
    int l = 0, r = n, ans = n;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (check(mid)) {
            ans = mid;
            r = mid - 1;
        }
        else {
            l = mid + 1;
        }
    }//sb;
    cout << ans << endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) 
        solve();
    return 0;
}
