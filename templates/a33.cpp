匈牙利 左边匹配右边的最大匹配数量
复杂度O(n*m)左边点乘以边的数量
#include <bits/stdc++.h>
using namespace std;
//vis避免找增广路径时候找到同一个点
const int MAXN = 1005;
const int MAXM = 100005;

int head[MAXN], to[MAXM], nxt[MAXM], tot;
int match[MAXN], vis[MAXN];
int n, m, k, ans;

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

bool dfs(int u) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v]) continue;
        vis[v] = 1;
        if (!match[v] || dfs(match[v])) {
            match[v] = u;
            return true;
        }
    }
    return false;
}

void solve() {
    cin >> n >> m >> k;
    for (int i = 0; i < k; ++i) {
        int a, b;
        cin >> a >> b;
        addEdge(a, b);
    }

    for (int i = 1; i <= n; ++i) {
        memset(vis, 0, sizeof(vis));
        if (dfs(i)) ++ans;
    }
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
复杂度是所有点的数量乘以根号边
const int MAXN = 1005;
const int MAXM = 200005;
const int INF = 0x3f3f3f3f;

int head[MAXN], to[MAXM], nxt[MAXM], tot;
int matchL[MAXN], matchR[MAXN]; // 左部匹配的右部，右部匹配的左部
int dist[MAXN];                 // BFS 分层距离（左部节点）
int n, m, k, ans;

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

bool bfs() {
    queue<int> q;
    for (int i = 1; i <= n; ++i) {
        if (!matchL[i]) {
            dist[i] = 0;
            q.push(i);
        } else {
            dist[i] = INF;
        }
    }
    bool found = false;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            int u2 = matchR[v];
            if (u2 == 0) {
                found = true; // 找到一条增广路（到达未匹配右部）
            } else if (dist[u2] == INF) {
                dist[u2] = dist[u] + 1;
                q.push(u2);
            }
        }
    }
    return found;
}

bool dfs(int u) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        int u2 = matchR[v];
        if (u2 == 0 || (dist[u2] == dist[u] + 1 && dfs(u2))) {
            matchL[u] = v;
            matchR[v] = u;
            return true;
        }
    }
    dist[u] = INF;
    return false;
}

void solve() {
    cin >> n >> m >> k;
    for (int i = 0; i < k; ++i) {
        int a, b;
        cin >> a >> b;
        addEdge(a, b);
    }

    while (bfs()) {
        for (int i = 1; i <= n; ++i) {
            if (!matchL[i] && dfs(i)) {
                ++ans;
            }
        }
    }

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 505;
const long long INF = 1e18;

int n, m;
long long w[MAXN][MAXN];
long long lx[MAXN], ly[MAXN], slack[MAXN];
int match[MAXN];
bool visx[MAXN], visy[MAXN];

bool dfs(int u) {
    visx[u] = true;
    for (int v = 1; v <= m; ++v) {
        if (visy[v]) continue;
        long long gap = lx[u] + ly[v] - w[u][v];
        if (gap == 0) {
            visy[v] = true;
            if (!match[v] || dfs(match[v])) {
                match[v] = u;
                return true;
            }
        } else if (gap < slack[v]) {
            slack[v] = gap;
        }
    }
    return false;
}

void solve() {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) {
        lx[i] = 0;
        for (int j = 1; j <= m; ++j) {
            cin >> w[i][j];
            w[i][j] = -w[i][j];
            lx[i] = max(lx[i], w[i][j]);
        }
    }
    for (int j = 1; j <= m; ++j) ly[j] = 0;
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) slack[j] = INF;
        while (true) {
            memset(visx, 0, sizeof(visx));
            memset(visy, 0, sizeof(visy));
            if (dfs(i)) break;
            long long d = INF;
            for (int j = 1; j <= m; ++j)
                if (!visy[j] && slack[j] < d) d = slack[j];
            for (int j = 1; j <= n; ++j)
                if (visx[j]) lx[j] -= d;
            for (int j = 1; j <= m; ++j) {
                if (visy[j]) ly[j] += d;
                else slack[j] -= d;
            }
        }
    }
    long long ans = 0;
    for (int j = 1; j <= m; ++j)
        if (match[j]) ans += w[match[j]][j];
    cout << -ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}//求边权最大或者最小n的三次方
