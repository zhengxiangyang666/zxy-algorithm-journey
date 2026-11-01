#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;

int n, m;
int deg[MAXN];
vector<set<int>> edge;

struct Node {
    int a, b, c;
};

void del(int u, int v) {
    if (edge[u].count(v)) {
        edge[u].erase(v);
        edge[v].erase(u);
        --deg[u];
        --deg[v];
    } else {
        edge[u].insert(v);
        edge[v].insert(u);
        ++deg[u];
        ++deg[v];
    }
}

void change(int a, int b, int c, vector<Node>& ans) {
    ans.push_back({a, b, c});
    del(a, b);
    del(b, c);
    del(c, a);
}

void solve() {
    cin >> n >> m;
    edge.assign(n + 1, set<int>());
    for (int i = 1; i <= n; ++i) deg[i] = 0;

    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        edge[u].insert(v);
        edge[v].insert(u);
        ++deg[u];
        ++deg[v];
    }

    vector<Node> ans;

    for (int i = 1; i <= n; ++i) {
        while (deg[i] >= 2) {
            auto it = edge[i].begin();
            int x = *it;
            int y = *next(it);
            change(i, x, y, ans);
        }
    }

    if (m == 0) {
        cout << 0 << endl;
        return;
    }

    int root = -1, leaf = -1;
    for (int i = 1; i <= n; ++i) {
        if (deg[i] == 1) {
            root = i;
            leaf = *edge[i].begin();
            break;
        }
    }

    for (int i = 1; i <= n; ++i) {
        if (i == root || i == leaf) continue;
        if (deg[i] == 1) {
            change(i, root, leaf, ans);
            leaf = i;
        }
    }

    cout << ans.size() << endl;
    for (auto &op : ans) {
        cout << op.a << ' ' << op.b << ' ' << op.c << endl;
    }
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
