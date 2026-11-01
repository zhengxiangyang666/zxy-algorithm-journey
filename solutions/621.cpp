#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100001;
const int MAXK = 200001;
const int MAXM = 200001;
const int MAXP = 20;

int t, n, m, q;
int edge[MAXM][3];

int father[MAXK];

int head[MAXK], nxt[MAXK], to[MAXK], cntg;
int nodeKey[MAXK], cntu;

int dep[MAXK];
int dfn[MAXK];
int seg[MAXK];
int stjump[MAXK][MAXP];
int cntd;

int lg2[MAXN];
int stmax[MAXN][MAXP];
int stmin[MAXN][MAXP];

void clear() {
    cntg = cntd = 0;
    for (int i = 1; i <= n * 2; ++i) head[i] = 0;
}

int find(int x) {
    if (father[x] == x) return x;
    return father[x] = find(father[x]);
}

void addEdge(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

bool cmpEdge(const int a, const int b) {
    return edge[a][2] < edge[b][2];
}

void kruskalRebuild() {
    for (int i = 1; i <= n; ++i) father[i] = i;
    vector<int> ids(m);
    for (int i = 1; i <= m; ++i) ids[i-1] = i;
    sort(ids.begin(), ids.end(), cmpEdge);
    cntu = n;
    for (int idx : ids) {
        int i = idx;
        int fu = find(edge[i][0]);
        int fv = find(edge[i][1]);
        if (fu != fv) {
            ++cntu;
            father[fu] = father[fv] = cntu;
            father[cntu] = cntu;
            nodeKey[cntu] = edge[i][2];
            addEdge(cntu, fu);
            addEdge(cntu, fv);
        }
    }
}

void dfs(int u, int fa) {
    dep[u] = dep[fa] + 1;
    dfn[u] = ++cntd;
    seg[cntd] = u;
    stjump[u][0] = fa;
    for (int p = 1; p < MAXP; ++p) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != fa) dfs(v, u);
    }
}

void buildst() {
    lg2[0] = -1;
    for (int i = 1; i <= n; ++i) {
        lg2[i] = lg2[i >> 1] + 1;
        stmax[i][0] = dfn[i];
        stmin[i][0] = dfn[i];
    }
    for (int p = 1; p <= lg2[n]; ++p) {
        for (int i = 1; i + (1 << p) - 1 <= n; ++i) {
            stmax[i][p] = max(stmax[i][p - 1], stmax[i + (1 << (p - 1))][p - 1]);
            stmin[i][p] = min(stmin[i][p - 1], stmin[i + (1 << (p - 1))][p - 1]);
        }
    }
}

int dfnmin(int l, int r) {
    int p = lg2[r - l + 1];
    return min(stmin[l][p], stmin[r - (1 << p) + 1][p]);
}

int dfnmax(int l, int r) {
    int p = lg2[r - l + 1];
    return max(stmax[l][p], stmax[r - (1 << p) + 1][p]);
}

int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    for (int p = MAXP - 1; p >= 0; --p) {
        if (dep[stjump[a][p]] >= dep[b]) {
            a = stjump[a][p];
        }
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

int query(int l, int r) {
    int x = seg[dfnmin(l, r)];
    int y = seg[dfnmax(l, r)];
    return nodeKey[lca(x, y)];
}

void solve() {
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i) {
        cin >> edge[i][0] >> edge[i][1];
        edge[i][2] = i;
    }
    clear();
    kruskalRebuild();
    dfs(cntu, 0);
    buildst();

    for (int i = 1; i <= q; ++i) {
        int l, r;
        cin >> l >> r;
        if (l == r) {
            cout << "0 ";
        } else {
            cout << query(l, r) << ' ';
        }
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
