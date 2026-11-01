#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int N = 200005;
int head[N], to[N << 1], nxt[N << 1], tot;
int d[N], fa[N], mx[N], vis[N], sz[N];
int ans[2][N];
int n, D, P;

void add(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs(int u) {
    mx[u] = d[u];
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa[u]) continue;
        fa[v] = u;
        d[v] = d[u] + 1;
        dfs(v);
        if (mx[v] > mx[u]) mx[u] = mx[v];
    }
}

void work(int x, int k) {
    vector<int> now, tmp;
    now.push_back(x);
    int cur = P, mn = 0;
    for (int i = 1; i < D; ++i) {
        ans[k][i] = cur;
        mn = 1e9;
        for (int u : now) {
            int c = 0;
            for (int e = head[u]; e; e = nxt[e]) {
                int v = to[e];
                if (v != fa[u] && mx[v] == D) ++c;
            }
            sz[u] = c;
            if (c < mn) mn = c;
        }
        tmp.clear();
        for (int u : now) if (sz[u] == mn)
            for (int e = head[u]; e; e = nxt[e]) {
                int v = to[e];
                if (v != fa[u] && mx[v] == D) tmp.push_back(v);
            }
        now = tmp;
        cur += mn;
    }
    ans[k][D] = mn;
}

void solve() {
    cin >> n;
    tot = 0;
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        vis[i] = 0;
    }
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }

    fa[1] = 0;
    d[1] = 1;
    dfs(1);

    int l = 1;
    for (int i = 2; i <= n; ++i) if (d[i] > d[l]) l = i;

    fa[l] = 0;
    d[l] = 1;
    dfs(l);

    int r = 1, len = 0;
    for (int i = 1; i <= n; ++i) if (d[i] > len) { len = d[i]; r = i; }
    for (int i = 1; i <= n; ++i) if (d[i] == len) vis[i] = 1;

    fa[r] = 0;
    d[r] = 1;
    dfs(r);
    for (int i = 1; i <= n; ++i) if (d[i] == len) vis[i] = 1;

    D = len;
    P = 0;
    for (int i = 1; i <= n; ++i) P += vis[i];

    work(r, 0);

    fa[l] = 0;
    d[l] = 1;
    dfs(l);
    work(l, 1);

    int p = 0, ok = 0;
    for (int i = 1; i <= D; ++i) {
        if (!ok) {
            if (ans[0][i] < ans[1][i]) { p = 0; ok = 1; }
            else if (ans[0][i] > ans[1][i]) { p = 1; ok = 1; }
        }
        cout << ans[p][i] << ' ';
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
