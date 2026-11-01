#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MAXM = MAXN << 1;

int head[MAXN], to[MAXM], nxt[MAXM], eid[MAXM], tot;
int sz[MAXN];
bool cut[MAXN];

void addEdge(int u, int v, int id) {
    to[++tot] = v;
    eid[tot] = id;
    nxt[tot] = head[u];
    head[u] = tot;
}

bool ans;

void dfs(int u, int fa) {
    if (!ans) return;
    int f = 0;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) {
            f = eid[e];
        } else {
            dfs(v, u);
            sz[u] += sz[v];
        }
    }
    sz[u]++; // 自身
    if (sz[u] == 3) {
        sz[u] = 0;
        cut[f] = true;
    } else if (sz[u] > 3) {
        ans = false;
    }
}

void solve() {
    int n;
    cin >> n;

    tot = 0;
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        sz[i] = 0;
        cut[i] = false;
    }
    // 清空边数组（其实不需要，因为tot归零，新边覆盖，但为了风格可循环）
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v, i);
        addEdge(v, u, i);
    }

    ans = (n % 3 == 0);
    dfs(1, 0);

    if (!ans) {
        cout << -1 << endl;
    } else {
        cout << n / 3 - 1 << endl;
        for (int i = 1; i < n; ++i) {
            if (cut[i]) cout << i << ' ';
        }
        cout << endl;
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
