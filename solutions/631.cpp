#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 1000005;

int n;
int val[MAXN];
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], tot;
int dfn[MAXN], cntd;
int x, y, skip;
i64 dp[MAXN][2];

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs(int u) {
    dfn[u] = ++cntd;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (!dfn[v]) {
            dfs(v);
        } else if (dfn[u] < dfn[v]) {
            x = u;
            y = v;
            skip = (e + 1) >> 1;
        }
    }
}

void dpOnTree(int u, int fa) {
    dp[u][0] = 0;
    dp[u][1] = val[u];
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa || ((e + 1) >> 1) == skip) continue;
        dpOnTree(v, u);
        dp[u][0] += max(dp[v][0], dp[v][1]);
        dp[u][1] += dp[v][0];
    }
}

i64 compute() {
    i64 ans = 0;
    for (int i = 1; i <= n; ++i) {
        if (!dfn[i]) {
            x = y = 0;
            dfs(i);
            dpOnTree(x, 0);
            i64 cur = dp[x][0];
            dpOnTree(y, 0);
            cur = max(cur, dp[y][0]);
            ans += cur;
        }
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> val[i];
        int v;
        cin >> v;
        addEdge(i, v);
        addEdge(v, i);
    }

    i64 ans = compute();
    cout << ans << '\n';
    return 0;
}
