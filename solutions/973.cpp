#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 500005;
const i64 INF = 0x3f3f3f3f3f3f3f3fLL;

int n, m, q;
int head[MAXN], to[MAXN], weight[MAXN], nxt[MAXN], cntg;
int dfn[MAXN], low[MAXN], color[MAXN], st[MAXN], tot, clr;
i64 dis[MAXN];
int f[MAXN], stk[MAXN], tt;
vector<int> rg[MAXN];

int addmod(int x, int y) {
    return x + y >= n ? x + y - n : x + y;
}

void addEdge(int a, int b, int c) {
    to[cntg] = b;
    weight[cntg] = c;
    nxt[cntg] = head[a];
    head[a] = cntg++;
}

void tarjan(int u) {
    stk[++tt] = u;
    dfn[u] = low[u] = ++tot;
    st[u] = 1;
    for (int i = head[u]; ~i; i = nxt[i]) {
        int v = to[i];
        if (!dfn[v]) {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (st[v]) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (dfn[u] == low[u]) {
        ++clr;
        while (stk[tt] != u) {
            int t = stk[tt--];
            st[t] = 0;
            color[t] = clr;
        }
        --tt;
        st[u] = 0;
        color[u] = clr;
    }
}

void dfs1(int u) {
    for (int i = head[u]; ~i; i = nxt[i]) {
        int v = to[i];
        if (color[u] != color[v]) continue;
        if (dis[v] == INF) {
            dis[v] = dis[u] + weight[i];
            dfs1(v);
        } else {
            if (dis[u] + weight[i] != dis[v]) {
                f[color[u]] |= 1;
            }
        }
    }
}

void solve() {
    cin >> n >> m >> q;
    memset(head, -1, sizeof(head));
    for (int i = 1; i <= m; ++i) {
        int a, b;
        cin >> a >> b;
        a = addmod(a % n, n);
        addEdge(a, addmod(a, addmod(b % n, n)), b);
    }
    for (int i = 0; i < n; ++i) {
        if (!dfn[i]) {
            tarjan(i);
        }
    }
    memset(dis, 0x3f, sizeof(dis));
    for (int i = 0; i < n; ++i) {
        if (dis[i] == INF) {
            dis[i] = 0;
            dfs1(i);
        }
    }
    for (int u = 0; u < n; ++u) {
        for (int i = head[u]; ~i; i = nxt[i]) {
            int v = to[i];
            if (color[u] == color[v]) continue;
            rg[color[v]].push_back(color[u]);
        }
    }
    queue<int> que;
    for (int i = 1; i <= clr; ++i) {
        if (f[i]) {
            st[i] = 1;
            que.push(i);
        }
    }
    while (!que.empty()) {
        int u = que.front();
        que.pop();
        int len = rg[u].size();
        for (int i = 0; i < len; ++i) {
            int v = rg[u][i];
            if (!st[v]) {
                st[v] = 1;
                que.push(v);
            }
        }
    }
    for (int i = 1; i <= q; ++i) {
        int x;
        cin >> x;
        x = addmod(x % n, n);
        cout << (st[color[x]] ? "Yes" : "No") << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
