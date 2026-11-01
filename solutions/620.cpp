#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 250000 + 5;
int n, m, q;
int father[MAXN], sz[MAXN], mx[MAXN];
int a[MAXN];
int dx[4] = {1, -1, 0, 0};
int dy[4] = {0, 0, 1, -1};

int find(int x) {
    if (father[x] == x) return x;
    int fa = find(father[x]);
    mx[x] = max(mx[x], mx[father[x]]);
    return father[x] = fa;
}

void unionSet(int x, int y) {
    int fx = find(x), fy = find(y);
    if (fx == fy) return;
    father[fx] = fy;
    sz[fy] += sz[fx];
    mx[fx] = a[y] - sz[fx] + 1;
}

void solve() {
    cin >> n >> m >> q;
    int total = n * m;
    for (int i = 0; i < total; ++i) {
        father[i] = i;
        sz[i] = 1;
        mx[i] = 0;
        a[i] = 0;
    }

    int pre = 0;
    while (q--) {
        int op, x, y;
        cin >> op >> x >> y;
        x ^= pre;
        y ^= pre;
        --x; --y;
        int id = x * m + y;

        if (op == 1) {
            int v;
            cin >> v;
            a[id] = v;
            sz[id] = 1;
            father[id] = id;
            mx[id] = 0;

            for (int d = 0; d < 4; ++d) {
                int nx = x + dx[d], ny = y + dy[d];
                if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
                int nid = nx * m + ny;
                if (a[nid] == 0) continue;
                unionSet(nid, id);
            }

            int ans = sz[find(id)] - 1;
            cout << ans << '\n';
            pre = ans;
        } else {
            find(id);
            int need = mx[id];
            int ans = max(0, need - a[id]);
            cout << ans << '\n';
            pre = ans;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
