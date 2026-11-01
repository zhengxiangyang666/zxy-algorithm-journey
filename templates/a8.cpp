#include <bits/stdc++.h>
using namespace std;
const int MAXN = 100005;
const int LOG = 20; // 2^19 > 100000
int head[MAXN], to[MAXN * 2], nxt[MAXN * 2], tot;
int up[MAXN][LOG];
int dep[MAXN];

void add_edge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs(int u, int fa) {
    up[u][0] = fa;
    for (int j = 1; j < LOG; ++j) {
        if (up[u][j - 1] != 0)
            up[u][j] = up[up[u][j - 1]][j - 1];
        else
            up[u][j] = 0;
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        dep[v] = dep[u] + 1;
        dfs(v, u);
    }
}

int lca(int a, int b) {
    if (dep[a] < dep[b]) swap(a, b);
    for (int p = LOG - 1; p >= 0; --p) {
        if (dep[up[a][p]] >= dep[b]) {
            a = up[a][p];
        }
    }
    if (a == b) return a;
    for (int p = LOG - 1; p >= 0; --p) {
        if (up[a][p] != up[b][p]) {
            a = up[a][p];
            b = up[b][p];
        }
    }
    return up[a][0];
}

