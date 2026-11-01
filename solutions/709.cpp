#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
int father[MAXN], sz[MAXN];
int n, m;
const int BIT = 30;

struct Node {
    int u, v, w;
};

void build() {
    for (int i = 1; i <= n; i++) {
        father[i] = i;
        sz[i] = 1;
    }
}

int find(int x) {
    if (father[x] != x)
        father[x] = find(father[x]);
    return father[x];
}

void unite(int x, int y) {
    int fx = find(x), fy = find(y);
    if (fx == fy) return;
    if (sz[fx] < sz[fy]) swap(fx, fy);
    father[fy] = fx;
    sz[fx] += sz[fy];
}

void solve() {
    cin >> n >> m;
    vector<Node> a(m);
    for (int i = 0; i < m; i++) {
        cin >> a[i].u >> a[i].v >> a[i].w;
    }

    vector<bool> deleted(m, false);
    int ans = 0;

    for (int bit = BIT; bit >= 0; bit--) {
        build();
        bool connected = true;

        for (int i = 0; i < m; i++) {
            if (deleted[i]) continue;
            if (a[i].w & (1 << bit)) continue;
            unite(a[i].u, a[i].v);
        }

        int root = find(1);
        for (int i = 2; i <= n; i++) {
            if (find(i) != root) {
                connected = false;
                break;
            }
        }

        if (!connected) {
            ans |= (1 << bit);
        } else {
            for (int i = 0; i < m; i++) {
                if (a[i].w & (1 << bit)) {
                    deleted[i] = true;
                }
            }
        }
    }

    cout << ans << endl;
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
