#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int n, m, d;
int fa[MAXN], sz[MAXN];

void build() {
    for (int i = 1; i <= n; ++i) {
        fa[i] = i;
        sz[i] = 1;
    }
}

int find(int x) {
    int r = x;
    while (fa[r] != r) r = fa[r];
    while (fa[x] != x) {
        int p = fa[x];
        fa[x] = r;
        x = p;
    }
    return r;
}

void unite(int x, int y) {
    int rx = find(x), ry = find(y);
    if (rx == ry) return;
    if (sz[rx] < sz[ry]) swap(rx, ry);
    fa[ry] = rx;
    sz[rx] += sz[ry];
}
void solve() {
    cin >> n >> m >> d;
    vector<pair<int, int>> edges;
    vector<int> one;
    vector<int> belong;
    build();
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        edges.push_back({ u, v });
        if (u == 1 || v == 1) {
            int other = (u == 1 ? v : u);
            one.push_back(other);
            belong.push_back(-1);
        }
        else {
            unite(u, v);
        }
    }
    for (int i = 0; i < (int)one.size(); ++i) {
        belong[i] = find(one[i]);
    }
    int cnt = 0;
    vector<char> vis(n + 1, 0);
    for (int i = 2; i <= n; ++i) {
        int rt = find(i);
        if (!vis[rt]) {
            vis[rt] = 1;
            ++cnt;
        }
    }
    if (d > (int)one.size() || d < cnt) {
        cout << "NO\n";
        return;
    }
    cout << "YES\n";
    build();
    vector<pair<int, int>> ans;
    vector<char> block_used(n + 1, 0);
    int need = d - cnt;
    for (int i = 0; i < (int)one.size(); ++i) {
        int v = one[i];
        int rt = belong[i];
        if (!block_used[rt]) {
            ans.push_back({ 1, v });
            unite(1, v);
            block_used[rt] = 1;
        }
        else if (need > 0) {
            ans.push_back({ 1, v });
            unite(1, v);
            --need;
        }
    }
    for (auto& e : edges) {
        int u = e.first, v = e.second;
        if (find(u) != find(v)) {
            unite(u, v);
            ans.push_back({ u, v });
        }
        if ((int)ans.size() == n - 1) break;
    }

    for (auto& e : ans) {
        cout << e.first << ' ' << e.second << '\n';
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
