#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 400005;
const int MAXK = 800005;
const int MAXP = 20;
struct Edge {
    int u, v, w, id;
};
int n, m, q;
Edge edge[MAXN];
int father[MAXK];
int head[MAXK], to[MAXK], nxt[MAXK], cntg;
int nodeKey[MAXK];
int edgeToTree[MAXN];
int cntu;

int dep[MAXK];
int stjump[MAXK][MAXP];
int leafsiz[MAXK];

// 并查集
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
    return a.w > b.w; // 降序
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
            edgeToTree[edge[i].id] = cntu;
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
    if (u <= n) leafsiz[u] = 1;
    else leafsiz[u] = 0;
    for (int e = head[u]; e; e = nxt[e]) {
        leafsiz[u] += leafsiz[to[e]];
    }
}

int query(int u, int limit) {
    for (int p = MAXP - 1; p >= 0; --p) {
        if (stjump[u][p] != 0 && nodeKey[stjump[u][p]] >= limit) {
            u = stjump[u][p];
        }
    }
    return leafsiz[u];
}

void solve() {
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i) {
        cin >> edge[i].u >> edge[i].v >> edge[i].w;
        edge[i].id = i;
    }
    kruskalRebuild();

    for (int i = 1; i <= cntu; ++i) {
        if (father[i] == i) dfs(i, 0);
    }

    int pendEdge[MAXN], pendVal[MAXN], cntp = 0;
    int limit = 0;
    while (q--) {
        int op;
        cin >> op;
        if (op == 1) {
            for (int i = 1; i <= cntp; ++i) {
                nodeKey[edgeToTree[pendEdge[i]]] = pendVal[i];
            }
            cntp = 0;
            cin >> limit;
        } else if (op == 2) {
            int x;
            cin >> x;
            cout << query(x, limit) << '\n';
        } else {
            int x, y;
            cin >> x >> y;
            if (edgeToTree[x] != 0) {
                pendEdge[++cntp] = x;
                pendVal[cntp] = y;
            }
        }
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
