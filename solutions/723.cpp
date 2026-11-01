#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int n;
int a[MAXN], fa[MAXN], vis[MAXN], sz[MAXN];
vector<int> g[MAXN];

void dfs(int u) {
    sz[u] = vis[u] = 1;
    for (int v : g[u]) {
        dfs(v);
        sz[u] += sz[v];
    }
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n + 1; ++i) {
        g[i].clear();
        vis[i] = sz[i] = 0;
    }
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        fa[i] = i + a[i];
        if (fa[i] < 1 || fa[i] > n) fa[i] = n + 1;
        g[fa[i]].push_back(i);
    }
    dfs(n + 1);
    i64 ans = 0;
    if (vis[1] == 1) {
        ans = 1LL * n * (2LL * n + 1);
        int u = 1;
        while (1 <= u && u <= n) {
            ans -= sz[u] + (n + 1 - sz[n + 1]);
            u = fa[u];
        }
    } else {
        int u = 1;
        while (vis[u] != 2) {
            ans += n + sz[n + 1];
            vis[u] = 2;
            u = fa[u];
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
