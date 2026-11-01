#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 500005;

int n, k, v;
vector<int> e[MAXN];

int dfs(int x, int fa) {
    int fr = 1e9, se = 1e9;
    for (int y : e[x]) {
        if (y == fa) continue;
        int d = dfs(y, x);
        if (d < se) se = d;
        if (se < fr) swap(fr, se);
    }
    if (fr == 1e9) return 0;
    if (se == 1e9) return fr + 1;
    if (fr + se < k) return 0;
    return fr + 1;
}

void solve() {
    cin >> n >> k >> v;
    for (int i = 1; i <= n; ++i) e[i].clear();
    for (int i = 1; i < n; ++i) {
        int u, vv;
        cin >> u >> vv;
        e[u].push_back(vv);
        e[vv].push_back(u);
    }
    if (dfs(v, 0)) cout << "NO" << endl;
    else cout << "YES" << endl;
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
