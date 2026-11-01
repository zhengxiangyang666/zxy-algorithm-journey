#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200001;

int n;
int color[MAXN];

int head[MAXN], nxt[MAXN], to[MAXN], tot;
int siz[MAXN], son[MAXN];

int colorCnt[MAXN];
int colorNum[MAXN];
int ans = 0;

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs1(int u) {
    siz[u] = 1;
    for (int e = head[u]; e; e = nxt[e]) {
        dfs1(to[e]);
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        siz[u] += siz[v];
        if (son[u] == 0 || siz[son[u]] < siz[v]) {
            son[u] = v;
        }
    }
}

void effect(int u) {
    colorCnt[color[u]]++;
    colorNum[colorCnt[color[u]] - 1]--;
    colorNum[colorCnt[color[u]]]++;
    for (int e = head[u]; e; e = nxt[e]) {
        effect(to[e]);
    }
}

void cancel(int u) {
    colorCnt[color[u]]--;
    colorNum[colorCnt[color[u]] + 1]--;
    colorNum[colorCnt[color[u]]]++;
    for (int e = head[u]; e; e = nxt[e]) {
        cancel(to[e]);
    }
}

void dfs2(int u, int keep) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != son[u]) {
            dfs2(v, 0);
        }
    }
    if (son[u]) {
        dfs2(son[u], 1);
    }

    colorCnt[color[u]]++;
    colorNum[colorCnt[color[u]] - 1]--;
    colorNum[colorCnt[color[u]]]++;

    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != son[u]) {
            effect(v);
        }
    }

    if (colorCnt[color[u]] * colorNum[colorCnt[color[u]]] == siz[u]) {
        ans++;
    }

    if (keep == 0) {
        cancel(u);
    }
}

void solve() {
    cin >> n;
    for (int i = 1, father; i <= n; ++i) {
        cin >> color[i] >> father;
        if (i != 1) {
            addEdge(father, i);
        }
    }

    dfs1(1);
    dfs2(1, 0);

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100001;

int n;
int color[MAXN];

int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], tot;
int fa[MAXN], siz[MAXN], son[MAXN];

int colorCnt[MAXN];
int maxCnt[MAXN];
i64 ans[MAXN];

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs1(int u, int f) {
    fa[u] = f;
    siz[u] = 1;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f) continue;
        dfs1(v, u);
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == f) continue;
        siz[u] += siz[v];
        if (son[u] == 0 || siz[son[u]] < siz[v]) {
            son[u] = v;
        }
    }
}

void effect(int u, int h) {
    colorCnt[color[u]]++;
    if (colorCnt[color[u]] == maxCnt[h]) {
        ans[h] += color[u];
    } else if (colorCnt[color[u]] > maxCnt[h]) {
        maxCnt[h] = colorCnt[color[u]];
        ans[h] = color[u];
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa[u]) continue;
        effect(v, h);
    }
}

void cancel(int u) {
    colorCnt[color[u]] = 0;
    maxCnt[u] = 0;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa[u]) continue;
        cancel(v);
    }
}

void dfs2(int u, int keep) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != fa[u] && v != son[u]) {
            dfs2(v, 0);
        }
    }
    if (son[u]) {
        dfs2(son[u], 1);
    }
    maxCnt[u] = maxCnt[son[u]];
    ans[u] = ans[son[u]];
    colorCnt[color[u]]++;
    if (colorCnt[color[u]] == maxCnt[u]) {
        ans[u] += color[u];
    } else if (colorCnt[color[u]] > maxCnt[u]) {
        maxCnt[u] = colorCnt[color[u]];
        ans[u] = color[u];
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != fa[u] && v != son[u]) {
            effect(v, u);
        }
    }
    if (keep == 0) {
        cancel(u);
    }
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> color[i];
    }
    for (int i = 1, u, v; i < n; ++i) {
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }

    dfs1(1, 0);
    dfs2(1, 0);

    for (int i = 1; i <= n; ++i) {
        cout << ans[i] << (i == n ? '\n' : ' ');
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
