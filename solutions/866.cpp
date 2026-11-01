#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MAXM = MAXN << 1;

int t, n, m;
int d[MAXN], fa[MAXN], vis[MAXN], siz;
int head[MAXN], to[MAXM], nxt[MAXM], tot;

int fd(int x) {
    return x == fa[x] ? x : fa[x] = fd(fa[x]);
}

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs(int u) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (!vis[v]) {
            vis[v] = 1;
            ++siz;
            dfs(v);
        }
    }
}

bool work() {
    cin >> n >> m;
    tot = 0;
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        d[i] = 0;
        fa[i] = i;
        vis[i] = 0;
    }

    for (int i = 1; i <= m; ++i) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
        ++d[u];
        ++d[v];
        fa[fd(u)] = fd(v);
    }

    int k = sqrt(n);
    if (k * k != n) return false;

    int p = fd(1);
    int t1 = 0, t2 = 0;
    for (int i = 1; i <= n; ++i) {
        if (fd(i) != p) return false;
        if (d[i] == 2) ++t1;
        else if (d[i] == 4) ++t2;
    }
    if (t2 != k || t1 != n - k) return false;

    for (int u = 1; u <= n; ++u) {
        if (d[u] != 4) continue;
        int cnt2 = 0, cnt4 = 0;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (d[v] == 2) ++cnt2;
            else if (d[v] == 4) ++cnt4;
        }
        vis[u] = 1;
        if (cnt2 != 2 || cnt4 != 2) return false;

        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (d[v] == 2) {
                siz = 0;
                dfs(v);
                break;
            }
        }
        if (siz != k - 1) return false;
    }
    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> t;
    while (t--) {
        cout << (work() ? "Yes" : "No") << endl;
    }
    return 0;
}
