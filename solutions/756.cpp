#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
const int MAXM = 200005;

int n, m;
int father[MAXN], sz[MAXN];
bool hasSpecial[MAXN];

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
        hasSpecial[i] = false;
    }
}

int find(int x) {
    if (father[x] != x) father[x] = find(father[x]);
    return father[x];
}

bool same(int x, int y) {
    return find(x) == find(y);
}

int unite(int x, int y) {
    int fx = find(x), fy = find(y);
    if (fx == fy) return fx;
    if (sz[fx] < sz[fy]) swap(fx, fy);
    father[fy] = fx;
    sz[fx] += sz[fy];
    hasSpecial[fx] = hasSpecial[fx] || hasSpecial[fy];
    return fx;
}

void kruskal() {
    sort(edges + 1, edges + m + 1, cmp);
    build();

    int k;
    cin >> k;
    for (int i = 1; i <= k; ++i) {
        int x;
        cin >> x;
        hasSpecial[x] = true;
    }

    if (k <= 1) {
        for (int i = 0; i < k; ++i) cout << 0 << '\n';
        return;
    }

    int ans = 0;
    int cnt = 0;
    for (int i = 1; i <= m; ++i) {
        int u = edges[i].u, v = edges[i].v, w = edges[i].w;
        int ru = find(u), rv = find(v);
        if (ru == rv) continue;

        if (hasSpecial[ru] && hasSpecial[rv]) {
            ans = max(ans, w);
        }

        int newRoot = unite(u, v);
        cnt++;
    }

    for (int i = 0; i < k; ++i) {
        cout << ans << '\n';
    }
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= m; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
    }
    kruskal();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
