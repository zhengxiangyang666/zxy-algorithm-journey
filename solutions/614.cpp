#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MAXK = 400005;
const int MAXM = 400005;
const int MAXP = 20;
const int INF = 0x3f3f3f3f;

struct Edge {
    int u, v, len, alt;
};

int t, n, m, q, k, s;
Edge edge[MAXM];

int headg[MAXN], nextg[MAXM << 1], tog[MAXM << 1], weightg[MAXM << 1];
int cntg;

int dist[MAXN];
bool visit[MAXN];

int father[MAXK];
int headk[MAXK], nextk[MAXK], tok[MAXK];
int cntk;
int nodeKey[MAXK];
int cntu;

int mindist[MAXK];
int stjump[MAXK][MAXP];

void addEdgeG(int u, int v, int w) {
    nextg[++cntg] = headg[u];
    tog[cntg] = v;
    weightg[cntg] = w;
    headg[u] = cntg;
}

void addEdgeK(int u, int v) {
    nextk[++cntk] = headk[u];
    tok[cntk] = v;
    headk[u] = cntk;
}

int find(int x) {
    if (father[x] == x) return x;
    return father[x] = find(father[x]);
}

void dijkstra() {
    for (int i = 1; i <= n; ++i) dist[i] = INF;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    dist[1] = 0;
    pq.push({0, 1});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d != dist[u]) continue;
        for (int e = headg[u]; e; e = nextg[e]) {
            int v = tog[e];
            if (dist[v] > d + weightg[e]) {
                dist[v] = d + weightg[e];
                pq.push({dist[v], v});
            }
        }
    }
}

bool cmpEdge(const Edge& a, const Edge& b) {
    return a.alt > b.alt;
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
            nodeKey[cntu] = edge[i].alt;
            addEdgeK(cntu, fu);
            addEdgeK(cntu, fv);
        }
    }
}

void dfs(int u, int fa) {
    stjump[u][0] = fa;
    for (int p = 1; p < MAXP; ++p) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    if (u <= n) mindist[u] = dist[u];
    else mindist[u] = INF;
    for (int e = headk[u]; e; e = nextk[e]) {
        int v = tok[e];
        if (v != fa) {
            dfs(v, u);
            mindist[u] = min(mindist[u], mindist[v]);
        }
    }
}

int query(int node, int line) {
    for (int p = MAXP - 1; p >= 0; --p) {
        if (stjump[node][p] > 0 && nodeKey[stjump[node][p]] > line) {
            node = stjump[node][p];
        }
    }
    return mindist[node];
}

void clear() {
    cntg = cntk = 0;
    for (int i = 1; i <= n; ++i) {
        headg[i] = 0;
        father[i] = 0;
    }
    for (int i = 1; i <= cntu; ++i) {
        headk[i] = 0;
    }
}

void solve() {
    cin >> n >> m;
    clear();
    for (int i = 1; i <= m; ++i) {
        cin >> edge[i].u >> edge[i].v >> edge[i].len >> edge[i].alt;
    }
    dijkstra();
    kruskalRebuild();
    dfs(cntu, 0);
    cin >> q >> k >> s;
    int lastAns = 0;
    while (q--) {
        int x, y;
        cin >> x >> y;
        x = (x + k * lastAns - 1) % n + 1;
        y = (y + k * lastAns) % (s + 1);
        lastAns = query(x, y);
        cout << lastAns << '\n';
    }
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
