#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 100005;
const int MAXM = 200005;
int head[MAXN], nxt[MAXM], to[MAXM], tot = 1;
int dfn[MAXN], low[MAXN], sta[MAXN], top, timer;
int belong[MAXN];
int ebccSiz[MAXN];
int ebccCnt;
vector<int> g[MAXN];
i64 subSize[MAXN];
int n, m;

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void tarjan(int u, int preEdge) {
    dfn[u] = low[u] = ++timer;
    sta[++top] = u;
    for (int e = head[u]; e; e = nxt[e]) {
        if (e == (preEdge ^ 1)) continue;
        int v = to[e];
        if (!dfn[v]) {
            tarjan(v, e);
            low[u] = min(low[u], low[v]);
        }
        else {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (dfn[u] == low[u]) {
        ++ebccCnt;
        int sz = 0;
        while (true) {
            int v = sta[top--];
            belong[v] = ebccCnt;
            ++sz;
            if (v == u) break;
        }
        ebccSiz[ebccCnt] = sz;
    }
}

void dfs(int u, int fa) {
    subSize[u] = ebccSiz[u];
    for (int v : g[u]) {
        if (v == fa) continue;
        dfs(v, u);
        subSize[u] += subSize[v];
    }
}
void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) head[i] = 0;
    tot = 1;
    timer = 0;
    top = 0;
    ebccCnt = 0;
    for (int i = 1; i <= n; ++i) {
        dfn[i] = low[i] = belong[i] = 0;
        g[i].clear();
    }
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }

    for (int i = 1; i <= n; ++i) {
        if (!dfn[i]) tarjan(i, 0);
    }

    for (int e = 2; e <= tot; e += 2) {
        int u = to[e ^ 1], v = to[e];
        int cu = belong[u], cv = belong[v];
        if (cu != cv) {
            g[cu].push_back(cv);
            g[cv].push_back(cu);
        }
    }

    if (ebccCnt == 1) {
        cout << 1LL * n * (n - 1) / 2 << endl;
        return;
    }

    dfs(1, 0);

    i64 maxLoss = 0;
    for (int u = 1; u <= ebccCnt; ++u) {
        for (int v : g[u]) {
            if (subSize[v] < subSize[u]) {
                i64 prod = subSize[v] * (n - subSize[v]);
                maxLoss = max(maxLoss, prod);
            }
        }
    }

    i64 ans = 1LL * n * (n - 1) / 2 - maxLoss;
    cout << ans << endl;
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


