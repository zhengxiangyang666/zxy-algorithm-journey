#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1000001;

int n;
int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], tot;
int len[MAXN], son[MAXN], dfn[MAXN], cntd;
int dp[MAXN];
int ansx[MAXN];

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void setdp(int u, int i, int v) {
    dp[dfn[u] + i] = v;
}

int getdp(int u, int i) {
    return dp[dfn[u] + i];
}

void dfs1(int u, int fa) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        dfs1(v, u);
        if (!son[u] || len[son[u]] < len[v]) {
            son[u] = v;
        }
    }
    len[u] = len[son[u]] + 1;
}

void dfs2(int u, int fa) {
    dfn[u] = ++cntd;
    setdp(u, 0, 1);
    ansx[u] = 0;

    if (son[u]) {
        dfs2(son[u], u);
        ansx[u] = ansx[son[u]] + 1;
    }

    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa || v == son[u]) continue;
        dfs2(v, u);
        for (int i = 1; i <= len[v]; ++i) {
            int val = getdp(u, i) + getdp(v, i - 1);
            setdp(u, i, val);
            if (val > getdp(u, ansx[u]) || (val == getdp(u, ansx[u]) && i < ansx[u])) {
                ansx[u] = i;
            }
        }
    }

    if (getdp(u, ansx[u]) == 1) {
        ansx[u] = 0;
    }
}

void solve() {
    cin >> n;
    for (int i = 1, u, v; i < n; ++i) {
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }

    dfs1(1, 0);
    dfs2(1, 0);

    for (int i = 1; i <= n; ++i) {
        cout << ansx[i] << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
