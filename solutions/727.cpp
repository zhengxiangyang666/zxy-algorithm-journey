#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 10005;
const int MAXM = 200005;
const int INF = 0x3f3f3f3f;

int head[MAXN], to[MAXM], nxt[MAXM], w[MAXM], tot;
int matchL[MAXN], matchR[MAXN];
int dist[MAXN];
int n, m;

void addEdge(int u, int v, int d) {
    to[++tot] = v;
    w[tot] = d;
    nxt[tot] = head[u];
    head[u] = tot;
}

bool bfs(int limit) {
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
        int u = q.front(); q.pop();
        for (int e = head[u]; e; e = nxt[e]) {
            if (w[e] > limit) continue;
            int v = to[e];
            int u2 = matchR[v];
            if (u2 == 0) {
                found = true;
            } else if (dist[u2] == INF) {
                dist[u2] = dist[u] + 1;
                q.push(u2);
            }
        }
    }
    return found;
}

bool dfs(int u, int limit) {
    for (int e = head[u]; e; e = nxt[e]) {
        if (w[e] > limit) continue;
        int v = to[e];
        int u2 = matchR[v];
        if (u2 == 0 || (dist[u2] == dist[u] + 1 && dfs(u2, limit))) {
            matchL[u] = v;
            matchR[v] = u;
            return true;
        }
    }
    dist[u] = INF;
    return false;
}

bool can(int limit) {
    for (int i = 1; i <= n; ++i) matchL[i] = 0;
    for (int i = 1; i <= n; ++i) matchR[i] = 0;
    int matching = 0;
    while (bfs(limit)) {
        for (int i = 1; i <= n; ++i) {
            if (!matchL[i] && dfs(i, limit)) {
                ++matching;
            }
        }
    }
    return matching == n;
}

void solve() {
    cin >> n >> m;
    tot = 0;
    for (int i = 1; i <= n; ++i) head[i] = 0;
    for (int i = 0; i < m; ++i) {
        int u, v, d;
        cin >> u >> v >> d;
        addEdge(v, u, d);
    }
    int lo = 0, hi = 1e9, ans = -1;
    while (lo <= hi) {
        int mid = (lo + hi) >> 1;
        if (can(mid)) {
            ans = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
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
