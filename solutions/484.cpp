#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005;
const int MAXM = 400005;
int head[MAXN], to[MAXM], nxt[MAXM], w[MAXM], tot;
int dep[MAXN], bestSon[MAXN];
i64 d1[MAXN], d2[MAXN], up[MAXN];
int n, k, c;
void add(int u, int v, int weight) {
    to[++tot] = v;
    w[tot] = weight;
    nxt[tot] = head[u];
    head[u] = tot;
}
void dfs1(int u, int fa) {
    d1[u] = d2[u] = 0;
    bestSon[u] = 0;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        dep[v] = dep[u] + 1;
        dfs1(v, u);
        i64 val = d1[v] + w[e];
        if (val > d1[u]) {
            d2[u] = d1[u];
            d1[u] = val;
            bestSon[u] = v;
        } else if (val > d2[u]) {
            d2[u] = val;
        }
    }
}
void dfs2(int u, int fa) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        i64 fromParent = up[u];
        if (bestSon[u] == v) fromParent = max(fromParent, d2[u]);
        else fromParent = max(fromParent, d1[u]);
        up[v] = fromParent + w[e];
        dfs2(v, u);
    }
}
void solve() {
    cin >> n >> k >> c;
    tot = 0;
    for (int i = 1; i <= n; i++) head[i] = 0;
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        add(u, v, k);
        add(v, u, k);
    }
    dep[1] = 0;
    dfs1(1, 0);
    up[1] = 0;
    dfs2(1, 0);
    i64 ans = 0;
    for (int i = 1; i <= n; i++) {
        i64 height = max(d1[i], up[i]);
        ans = max(ans, height - dep[i] * 1LL * c);
    }
    cout << ans << '\n';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
