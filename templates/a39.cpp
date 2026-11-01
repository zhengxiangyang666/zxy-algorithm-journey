#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MAXM = 300005;
const int MAXP = 20;

struct Edge {
    int u, v, w;
};

int n, m, q;
Edge edge[MAXM];
int father[MAXN];
int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], cntg;
int nodeKey[MAXN];
int cntu;

int dep[MAXN];
int stjump[MAXN][MAXP];

int find(int x) {
    if (father[x] == x) return x;
    return father[x] = find(father[x]);
}

void addEdge(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

bool cmpEdge(const Edge& a, const Edge& b) {
    return a.w < b.w;
}

void kruskalRebuild() {
    for (int i = 1; i <= n; ++i) father[i] = i;
    sort(edge + 1, edge + m + 1, cmpEdge);
    cntu = n;
    for (int i = 1; i <= m; ++i) {
        int fu = find(edge[i].u);
        int fv = find(edge[i].v);
        if (fu != fv) {
            ++cntu;
            father[fu] = father[fv] = cntu;
            father[cntu] = cntu;
            nodeKey[cntu] = edge[i].w;
            addEdge(cntu, fu);
            addEdge(cntu, fv);
        }
    }
}
void dfs(int u, int fa) {
    stjump[u][0] = fa;
    for (int p = 1; p < MAXP; ++p) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = head[u]; e; e = nxt[e]) {
        dfs(to[e], u);
    }
    leafsiz[u] = (u <= n ? 1 : 0);
    for (int e = head[u]; e; e = nxt[e]) {
        leafsiz[u] += leafsiz[to[e]];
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        cin >> edge[i].u >> edge[i].v >> edge[i].w;
    }
    kruskalRebuild();

    for (int i = 1; i <= cntu; ++i) {
        if (father[i] == i) dfs(i, 0);
    }

    cin >> q;
    while (q--) {
        int x, y;
        cin >> x >> y;
        if (find(x) != find(y)) {
            cout << "impossible\n";
        } else {
            cout << nodeKey[lca(x, y)] << '\n';
        }
    }
    return 0;
}
