#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
const int MAXK = 200005;
const int MAXP = 20;

struct Edge {
    int u, v, w;
};

int n, m, q;
Edge edge[MAXN];
int father[MAXK];
int head[MAXK], toEdge[MAXK], nxt[MAXK], cntg;
int nodeKey[MAXK];
int cntu;

int leafsiz[MAXK];
int stjump[MAXK][MAXP];

void addEdge(int u, int v) {
    toEdge[++cntg] = v;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

int find(int x) {
    if (father[x] == x) return x;
    return father[x] = find(father[x]);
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
    if (u <= n) leafsiz[u] = 1;
    else leafsiz[u] = 0;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = toEdge[e];
        if (v != fa) {
            dfs(v, u);
            leafsiz[u] += leafsiz[v];
        }
    }
}

bool check(int x, int y, int z, int limit) {
    for (int p = MAXP - 1; p >= 0; --p) {
        if (stjump[x][p] != 0 && nodeKey[stjump[x][p]] <= limit) {
            x = stjump[x][p];
        }
    }
    for (int p = MAXP - 1; p >= 0; --p) {
        if (stjump[y][p] != 0 && nodeKey[stjump[y][p]] <= limit) {
            y = stjump[y][p];
        }
    }
    if (x == y) {
        return leafsiz[x] >= z;
    } else {
        return leafsiz[x] + leafsiz[y] >= z;
    }
}

int query(int x, int y, int z) {
    int l = 1, r = m, ans = 0;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (check(x, y, z, mid)) {
            ans = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        cin >> edge[i].u >> edge[i].v;
        edge[i].w = i;
    }
    kruskalRebuild();
    dfs(cntu, 0);

    cin >> q;
    while (q--) {
        int x, y, z;
        cin >> x >> y >> z;
        cout << query(x, y, z) << '\n';
    }
    return 0;
}
