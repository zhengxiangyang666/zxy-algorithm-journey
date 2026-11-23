#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2005;

int n, m, V;
string col[MAXN];
int mt[MAXN], vis[MAXN];

bool dfs(int v) {
    for (int x = 1; x <= V; ++x) {
        if (vis[x] || x == v) continue;
        int ok = 1;
        for (int i = 0; i < n; ++i)
            if (col[v][i] == '1' && col[x][i] == '0') ok = 0;
        if (!ok) continue;
        vis[x] = 1;
        if (mt[x] == -1 || dfs(mt[x])) {
            mt[x] = v;
            return true;
        }
    }
    return false;
}

void solve() {
    cin >> n >> m;
    vector<string> a(n);
    for (int i = 0; i < n; ++i) {
        a[i].resize(m);
        for (int j = 0; j < m; ++j) cin >> a[i][j];
    }
    for (int j = 0; j < m; ++j) {
        col[j + 1].clear();
        for (int i = 0; i < n; ++i) col[j + 1] += a[i][j];
    }
    sort(col + 1, col + m + 1);
    V = unique(col + 1, col + m + 1) - col - 1;
    for (int i = 1; i <= V; ++i) mt[i] = -1;
    int nu = 0;
    for (int i = 1; i <= V; ++i) {
        fill(vis + 1, vis + V + 1, 0);
        if (dfs(i)) ++nu;
    }
    cout << V - nu << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
