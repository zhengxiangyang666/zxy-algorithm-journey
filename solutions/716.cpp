#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int n;
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], cntg;
int dfn[MAXN], from[MAXN], cntd;
int a[MAXN], c[MAXN];
i64 loss = 0;

void addEdge(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void dfs(int u, int fa) {
    dfn[u] = ++cntd;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        if (!dfn[v]) {
            from[v] = u;
            dfs(v, u);
        } else if (dfn[u] < dfn[v]) {
            int mn = c[v];
            for (int x = v; x != u; x = from[x]) {
                mn = min(mn, c[x]);
            }
            mn = min(mn, c[u]);
            loss += mn;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= n; ++i) cin >> c[i];

    for (int i = 1; i <= n; ++i) {
        addEdge(i, a[i]);
        addEdge(a[i], i);
    }

    i64 sumC = 0;
    for (int i = 1; i <= n; ++i) sumC += c[i];

    for (int i = 1; i <= n; ++i) {
        if (!dfn[i]) dfs(i, 0);
    }

    i64 ans = 2 * sumC - loss;
    cout << ans << '\n';
    return 0;
}
