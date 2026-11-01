#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100010;
int father[MAXN], sz[MAXN], n;

void build() {
    for (int i = 1; i <= n; i++) {
        father[i] = i;
        sz[i] = 1;
    }
}

int find(int x) {
    if (father[x] != x) father[x] = find(father[x]);
    return father[x];
}

void unite(int x, int y) {
    int fx = find(x), fy = find(y);
    if (fx != fy) {
        if (sz[fx] >= sz[fy]) {
            sz[fx] += sz[fy];
            father[fy] = fx;
        } else {
            sz[fy] += sz[fx];
            father[fx] = fy;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int m;
        cin >> n >> m;
        build();
        int ans = m;
        for (int i = 0; i < m; i++) {
            int x, y;
            cin >> x >> y;
            if (x == y) { ans--; continue; }
            if (find(x) == find(y)) ans++;
            else unite(x, y);
        }
        cout << ans << '\n';
    }
    return 0;
}
