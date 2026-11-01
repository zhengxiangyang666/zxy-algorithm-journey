#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 500010;
vector<int> g[MAXN];
int a[MAXN];
bool res[MAXN];

void dfs(int u, int fa) {
    map<int, int> cnt;
    for (int v : g[u]) {
        if (v == fa) continue;
        if (a[v] == a[u]) res[a[v]] = true;
        if (fa != 0 && a[v] == a[fa]) res[a[v]] = true;
        cnt[a[v]]++;
        if (cnt[a[v]] == 2) res[a[v]] = true;
        dfs(v, u);
    }
}

void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= n; ++i) g[i].clear();
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for (int i = 1; i <= n; ++i) res[i] = false;
    dfs(1, 0);
    for (int i = 1; i <= n; ++i) cout << (res[i] ? '1' : '0');
    cout << endl;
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
