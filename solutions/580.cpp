#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;

int head[MAXN], to[MAXN * 2], nxt[MAXN * 2], tot;
int dep[MAXN];
vector<int> nodesAtDepth[MAXN];

void add(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs(int u, int fa) {
    dep[u] = dep[fa] + 1;
    nodesAtDepth[dep[u]].push_back(u);
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        dfs(v, u);
    }
}

void solve() {
    int n, s, e;
    cin >> n >> s >> e;

    tot = 0;
    for (int i = 1; i <= n; i++) {
        head[i] = 0;
        dep[i] = 0;
        nodesAtDepth[i].clear();
    }

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }

    dep[0] = 0;
    dfs(e, 0);

    for (int i = n; i >= 1; i--) {
        for (int v : nodesAtDepth[i]) {
            cout << v << ' ';
        }
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) solve();

    return 0;
}
