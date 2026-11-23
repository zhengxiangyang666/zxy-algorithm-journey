#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100010;
const int INF = 1e9;

int n, m, k;
vector<int> vis[MAXN];
int f[MAXN];

void solve() {
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i) {
        int c;
        cin >> c;
        for (int j = 0; j < c; ++j) {
            int y;
            cin >> y;
            vis[i].push_back(y);
        }
    }

    for (int i = 0; i <= n; ++i) f[i] = INF;
    f[0] = 0;
    int last = 0;

    for (int i = 1; i <= m; ++i) {
        int a;
        cin >> a;

        int cost = f[0];
        int none = INF;
        for (int y : vis[last]) {
            int v = f[y];
            if (find(vis[a].begin(), vis[a].end(), y) != vis[a].end()) continue;
            f[y] = INF;
            if (find(vis[y].begin(), vis[y].end(), a) != vis[y].end()) cost = min(cost, v);
            else none = min(none, v);
        }

        ++cost;
        for (int x : vis[a]) f[x] = min(f[x], cost);
        if (vis[a].empty()) none = min(none, cost);
        f[0] = none;
        last = a;
    }

    int ans = f[0];
    for (int x : vis[last]) ans = min(ans, f[x]);
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
