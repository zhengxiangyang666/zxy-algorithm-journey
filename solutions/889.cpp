#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int n, q;
const int MASK = 1 << 12;
const int MAXN = 1e3 + 5;

int fa[MAXN][MASK], sz[MAXN][MASK];

int find(int i, int mask) {
    if (fa[i][mask] != i) {
        fa[i][mask] = find(fa[i][mask], mask);
    }
    return fa[i][mask];
}

bool isame(int x, int y, int mask) {
    return find(y, mask) == find(x, mask);
}

void build() {
    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j < MASK; ++j) {
            fa[i][j] = i;
            sz[i][j] = 1;
        }
    }
}

void unions(int u, int v, int mask) {
    int fx = find(u, mask), fy = find(v, mask);
    if (fx != fy) {
        if (sz[fx][mask] >= sz[fy][mask]) {
            sz[fx][mask] += sz[fy][mask];
            fa[fy][mask] = fx;
        } else {
            sz[fy][mask] += sz[fx][mask];
            fa[fx][mask] = fy;
        }
    }
}

void add(int u, int v, int w) {
    for (int mask = w; ; mask = (mask - 1) & w) {
        unions(u, v, mask);
        if (mask == 0) break;
    }
}

i64 query(int u, int v) {
    if (find(u, 0) != find(v, 0)) return -1;
    int cur = 0;
    for (int i = 11; i >= 0; --i) {
        int tmp = cur | (1 << i);
        if (isame(u, v, tmp)) {
            cur = tmp;
        }
    }
    return cur;
}

void solve() {
    cin >> n >> q;
    i64 ans = 0;
    build();
    while (q--) {
        char op;
        int u, v, w;
        cin >> op;
        if (op == '+') {
            cin >> u >> v >> w;
            add(u, v, w);
        } else {
            cin >> u >> v;
            ans += query(u, v);
        }
    }
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
