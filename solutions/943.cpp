#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

struct Edge {
    int u, v, w;
    bool operator < (const Edge &o) const {
        return w < o.w;
    }
} edge[MAXN << 1];

int T, n, m, K;
int fa[MAXN], siz[MAXN];

int findRoot(int x) {
    if (x != fa[x]) {
        fa[x] = findRoot(fa[x]);
    }
    return fa[x];
}

bool unite(int x, int y) {
    x = findRoot(x);
    y = findRoot(y);
    if (x == y) return false;
    fa[x] = y;
    return true;
}

void solve() {
    cin >> n >> m >> K;
    for (int i = 1; i <= m; ++i) {
        cin >> edge[i].u >> edge[i].v >> edge[i].w;
    }
    for (int i = 1; i <= n; ++i) {
        fa[i] = i;
    }
    sort(edge + 1, edge + m + 1);
    i64 ans = 0, mx = 0;
    for (int i = 1; i <= m; ++i) {
        if (unite(edge[i].u, edge[i].v)) {
            mx = max(mx, (i64)edge[i].w);
            ans += (edge[i].w > K ? edge[i].w - K : 0);
        }
    }
    if (mx < K) {
        ans = 0x3f3f3f3f3f3f3f3fLL;
        for (int i = 1; i <= m; ++i) {
            ans = min(ans, (i64)abs(edge[i].w - K));
        }
    }
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
