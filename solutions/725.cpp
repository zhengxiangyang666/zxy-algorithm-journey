#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
const int MAXM = 200005;

int n, m, k;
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

// 返回 {生成树中最大边权, 总调整代价}
pair<int, i64> kruskal() {
    sort(edges + 1, edges + m + 1, cmp);
    build();
    int mx = 0;
    i64 cost = 0;
    int cnt = 0;
    for (int i = 1; i <= m; ++i) {
        int u = edges[i].u, v = edges[i].v, w = edges[i].w;
        if (!same(u, v)) {
            unite(u, v);
            mx = w;                     // 因为边权升序，最后加入的就是最大边
            cost += max(0, w - k);      // 只对 >k 的边累加差值
            cnt++;
            if (cnt == n - 1) break;
        }
    }
    return {mx, cost};
}

void solve() {
    cin >> n >> m >> k;
    int diff = 1e9;
    for (int i = 1; i <= m; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        diff = min(diff, abs(edges[i].w - k));
    }

    pair<int, i64> res = kruskal();
    int mx = res.first;
    i64 cost = res.second;

    if (mx < k) {
        cout << diff << '\n';
    } else {
        cout << cost << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
