#include <bits/stdc++.h>
using namespace std;

const int MAXN   = 200005;
const int MAXM   = 300005;
const int MAXTOT = 400005;
const int MAXP   = 20;
struct Edge {
    int u, v;
};
int n, m, q;
Edge edge[MAXM];
int father[MAXTOT];
int head[MAXTOT], nxt[MAXTOT << 1], to[MAXTOT << 1], cntg;
int nodeKey[MAXTOT];
int cntu;
int dep[MAXTOT];
int stjump[MAXTOT][MAXP];
int find(int x) {
    if (father[x] == x) return x;
    return father[x] = find(father[x]);
}
void addEdge(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = head[u];
    head[u] = cntg;
}
void kruskalRebuild() {
    for (int i = 1; i <= n; ++i) father[i] = i;
    cntu = n;
    for (int i = 1; i <= m; ++i) {          
        int fu = find(edge[i].u);
        int fv = find(edge[i].v);
        if (fu != fv) {
            ++cntu;
            father[fu] = father[fv] = cntu;
            father[cntu] = cntu;
            nodeKey[cntu] = i;
            addEdge(cntu, fu);
            addEdge(cntu, fv);
        }
    }
}
void dfs(int u, int fa) {
    dep[u] = dep[fa] + 1;
    stjump[u][0] = fa;
    for (int p = 1; p < MAXP; ++p) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != fa) dfs(v, u);
    }
}
int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    for (int p = MAXP - 1; p >= 0; --p) {
        if (dep[stjump[a][p]] >= dep[b]) a = stjump[a][p];
    }
    if (a == b) return a;
    for (int p = MAXP - 1; p >= 0; --p) {
        if (stjump[a][p] != stjump[b][p]) {
            a = stjump[a][p];
            b = stjump[b][p];
        }
    }
    return stjump[a][0];
}
int T[MAXN];
int lg[MAXN];
int st[MAXN][MAXP];
void buildST() {
    for (int i = 1; i <= n - 1; ++i) T[i] = nodeKey[lca(i, i + 1)];
    lg[1] = 0;
    for (int i = 2; i <= n; ++i) lg[i] = lg[i >> 1] + 1;
    for (int i = 1; i <= n - 1; ++i) st[i][0] = T[i];
    for (int p = 1; (1 << p) <= n; ++p) {
        for (int i = 1; i + (1 << p) - 1 <= n - 1; ++i) {
            st[i][p] = max(st[i][p - 1], st[i + (1 << (p - 1))][p - 1]);
        }
    }
}
int rangeMax(int L, int R) {
    if (L > R) return 0;
    int len = R - L + 1, p = lg[len];
    return max(st[L][p], st[R - (1 << p) + 1][p]);
}
void solve() {
    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        cin >> edge[i].u >> edge[i].v;
    }
    kruskalRebuild();
    for (int i = 1; i <= cntu; ++i) {
        if (father[i] == i) dfs(i, 0);
    }
    buildST();
    cin >> q;
    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << rangeMax(l, r - 1) << '\n';
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
