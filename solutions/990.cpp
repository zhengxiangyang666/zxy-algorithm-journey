#include <bits/stdc++.h>
using namespace std;

const int MAXN = 40005;
const int MAXM = 400005;
const int INF = 0x3f3f3f3f;

int head[MAXN], to[MAXM], nxt[MAXM], tot;
int matchL[MAXN], matchR[MAXN];
int dist[MAXN];
int n, ans;

int dx[8] = {1, -1, 1, -1, 3, -3, 3, -3};
int dy[8] = {3, 3, -3, -3, 1, 1, -1, -1};
bool bad[205][205];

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
                found = true;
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
    int N, M, K;
    cin >> N >> M >> K;
    int cnt = 0;
    for (int i = 1; i <= K; ++i) {
        int x, y;
        cin >> x >> y;
        if (!bad[x][y]) {
            bad[x][y] = true;
            ++cnt;
        }
    }
    n = N * M;
    for (int i = 1; i <= N; ++i)
        for (int j = 1; j <= M; ++j) {
            if (bad[i][j] || i % 2 == 0) continue;
            for (int d = 0; d < 8; ++d) {
                int x = i + dx[d], y = j + dy[d];
                if (x < 1 || y < 1 || x > N || y > M || bad[x][y]) continue;
                addEdge((i - 1) * M + j, (x - 1) * M + y);
            }
        }
    while (bfs()) {
        for (int i = 1; i <= n; ++i) {
            if (!matchL[i] && dfs(i)) ++ans;
        }
    }
    cout << (long long)N * M - cnt - ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 40005;
const int MAXM = 400005;

int head[MAXN], to[MAXM], nxt[MAXM], tot;
int matchR[MAXN];
bool vis[MAXN];
int ans;

int dx[8] = {1, -1, 1, -1, 3, -3, 3, -3};
int dy[8] = {3, 3, -3, -3, 1, 1, -1, -1};
bool bad[205][205];

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

bool dfs(int u) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v]) continue;
        vis[v] = true;
        if (!matchR[v] || dfs(matchR[v])) {
            matchR[v] = u;
            return true;
        }
    }
    return false;
}

void solve() {
    int N, M, K;
    cin >> N >> M >> K;
    int cnt = 0;
    for (int k = 1; k <= K; ++k) {
        int x, y;
        cin >> x >> y;
        if (!bad[x][y]) {
            bad[x][y] = true;
            ++cnt;
        }
    }
    for (int i = 1; i <= N; i += 2)
        for (int j = 1; j <= M; ++j) {
            if (bad[i][j]) continue;
            for (int d = 0; d < 8; ++d) {
                int x = i + dx[d], y = j + dy[d];
                if (x < 1 || y < 1 || x > N || y > M || bad[x][y]) continue;
                addEdge((i - 1) * M + j, (x - 1) * M + y);
            }
        }
    for (int i = 1; i <= N; i += 2)
        for (int j = 1; j <= M; ++j) {
            memset(vis, 0, sizeof(vis));
            if (dfs((i - 1) * M + j)) ++ans;
        }
    cout << (long long)N * M - cnt - ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 55;
const int MAXM = 2505;

int head[MAXN], to[MAXM], nxt[MAXM], tot;
int matchR[MAXN];
bool vis[MAXN];
int stu[MAXN], home[MAXN];
bool know[MAXN][MAXN];

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

bool dfs(int u) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v]) continue;
        vis[v] = true;
        if (!matchR[v] || dfs(matchR[v])) {
            matchR[v] = u;
            return true;
        }
    }
    return false;
}

void solve() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        memset(head, 0, sizeof(head));
        memset(matchR, 0, sizeof(matchR));
        tot = 0;
        for (int i = 1; i <= n; ++i) cin >> stu[i];
        for (int i = 1; i <= n; ++i) cin >> home[i];
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) cin >> know[i][j];
        int need = 0;
        for (int i = 1; i <= n; ++i) {
            if (stu[i] && home[i]) continue;
            ++need;
            for (int j = 1; j <= n; ++j)
                if (stu[j] && (know[i][j] || i == j)) addEdge(i, j);
        }
        int cnt = 0;
        for (int i = 1; i <= n; ++i) {
            if (stu[i] && home[i]) continue;
            memset(vis, 0, sizeof(vis));
            if (dfs(i)) ++cnt;
        }
        cout << (cnt == need ? "^_^" : "T_T") << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 205;
const int MAXM = 40005;

int head[MAXN], to[MAXM], nxt[MAXM], tot;
int matchR[MAXN];
bool vis[MAXN];

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

bool dfs(int u) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v]) continue;
        vis[v] = true;
        if (!matchR[v] || dfs(matchR[v])) {
            matchR[v] = u;
            return true;
        }
    }
    return false;
}

void solve() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        memset(head, 0, sizeof(head));
        memset(matchR, 0, sizeof(matchR));
        tot = 0;
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= n; ++j) {
                int x;
                cin >> x;
                if (x) addEdge(i, j);
            }
        int cnt = 0;
        for (int i = 1; i <= n; ++i) {
            memset(vis, 0, sizeof(vis));
            if (dfs(i)) ++cnt;
        }
        cout << (cnt == n ? "Yes" : "No") << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
