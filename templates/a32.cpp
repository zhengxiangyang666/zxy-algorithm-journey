const int MAXN = 100005;
const int MAXM = 200005;
int n, m;
int father[MAXN], sz[MAXN];
struct Edge {
    int u, v, w;
} edges[MAXM];

bool cmp(const Edge& a, const Edge& b) {
    return a.w < b.w;
}
void build() {
    for (int i = 1; i <= n; ++i) {
        father[i] = i;
        sz[i] = 1;
    }
}
int find(int x) {
    if (father[x] != x) father[x] = find(father[x]);
    return father[x];
}
bool same(int x, int y) {
    return find(x) == find(y);
}
void unite(int x, int y) {
    int fx = find(x), fy = find(y);
    if (fx == fy) return;
    if (sz[fx] < sz[fy]) swap(fx, fy);
    father[fy] = fx;
    sz[fx] += sz[fy];
}
i64 kruskal() {
    sort(edges + 1, edges + m + 1, cmp);
    build();
    i64 ans = 0;
    int cnt = 0;
    for (int i = 1; i <= m; ++i) {
        int u = edges[i].u, v = edges[i].v, w = edges[i].w;
        if (!same(u, v)) {
            unite(u, v);
            ans += w;
            ++cnt;
            if (cnt == n - 1) break;
        }
    }
    if (cnt < n - 1) return -1;
    return ans;
}
void solve() {
    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }
    cout << kruskal() << endl;
}
