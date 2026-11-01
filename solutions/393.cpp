#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
int head[MAXN], to[MAXN * 2], nxt[MAXN * 2], indeg[MAXN], tot;

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void solve() {
    int n, k;
    cin >> n >> k;

    vector<vector<int>> seq(k, vector<int>(n));
    for (int i = 0; i < k; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> seq[i][j];
        }
    }

    if (n == 1) {
        cout << "YES" << endl;
        return;
    }

    tot = 0;
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        indeg[i] = 0;
    }

    set<pair<int, int>> edges;

    for (int i = 0; i < k; ++i) {
        for (int j = 1; j < n - 1; ++j) {
            int u = seq[i][j];
            int v = seq[i][j + 1];
            if (edges.count({u, v})) continue;
            edges.insert({u, v});
            addEdge(u, v);
            indeg[v]++;
        }
    }

    queue<int> q;
    for (int i = 1; i <= n; ++i) {
        if (indeg[i] == 0) q.push(i);
    }

    int cnt = 0;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        ++cnt;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (--indeg[v] == 0) q.push(v);
        }
    }

    cout << (cnt == n ? "YES" : "NO") << endl;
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
