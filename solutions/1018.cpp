#include <bits/stdc++.h>
using namespace std;
typedef long long i64;

const int MAXV = 1000000;
const int N = 200005;
int n;
int a[N], b[N], cnt[MAXV + 1];
vector<pair<int, int>> g[MAXV + 1];
bool used[N], swp[N];

void dfs(int u) {
    while (!g[u].empty()) {
        int v = g[u].back().first, id = g[u].back().second;
        g[u].pop_back();
        if (used[id]) continue;
        used[id] = 1;
        if (a[id] != b[id] && b[id] == v) swp[id] = 1;
        dfs(v);
    }
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= n; ++i) cin >> b[i];
    for (int i = 1; i <= n; ++i) {
        ++cnt[a[i]];
        ++cnt[b[i]];
    }
    for (int i = 1; i <= MAXV; ++i) {
        if (cnt[i] & 1) { cout << -1 << '\n'; return; }
    }
    for (int i = 1; i <= n; ++i) {
        if (a[i] == b[i]) continue;
        g[a[i]].push_back({b[i], i});
        g[b[i]].push_back({a[i], i});
    }
    for (int i = 1; i <= MAXV; ++i)
        if (!g[i].empty()) dfs(i);
    for (int i = 1; i <= n; ++i) cout << (swp[i] ? b[i] : a[i]) << ' ';
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    solve();
    return 0;
}
