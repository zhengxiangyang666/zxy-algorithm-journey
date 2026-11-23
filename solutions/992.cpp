#include <bits/stdc++.h>
using namespace std;
const int MAXN = 10005;
const int MAXM = 20010;
int head[MAXN], to[MAXM], nxt[MAXM], tot;
int matchL[MAXN], matchR[MAXN];
bool vis[MAXN], fin[MAXN];
int n;

void addEdge(int u, int v) { to[++tot] = v; nxt[tot] = head[u]; head[u] = tot; }

bool dfs(int u) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (vis[v]) continue;
        vis[v] = true;
        if (matchR[v] == -1 || (!fin[matchR[v]] && dfs(matchR[v]))) {
            matchR[v] = u;
            matchL[u] = v;
            return true;
        }
    }
    return false;
}

void solve() {
    cin >> n;
    for (int i = 0; i < n; ++i) matchR[i] = -1;
    for (int i = 0; i < n; ++i) {
        int d; cin >> d;
        int x = ((i - d) % n + n) % n;
        int y = (i + d) % n;
        if (x > y) swap(x, y);
        if (y != x) addEdge(i, y);
        addEdge(i, x);
    }
    for (int i = 0; i < n; ++i) {
        memset(vis, 0, sizeof(vis));
        if (!dfs(i)) { cout << "No Answer" << '\n'; return; }
    }
    for (int i = 0; i < n; ++i) {
        int w = matchL[i];
        for (int e = head[i]; e; e = nxt[e]) {
            int v = to[e];
            if (v >= w) break;
            int u = matchR[v];
            if (fin[u]) continue;
            matchR[w] = -1;
            memset(vis, 0, sizeof(vis));
            vis[v] = true;
            if (dfs(u)) { matchR[v] = i; matchL[i] = v; break; }
            matchR[w] = i;
        }
        fin[i] = true;
    }
    for (int i = 0; i < n; ++i) { if (i) cout << ' '; cout << matchL[i]; }
    cout << '\n';
}

int main() { ios::sync_with_stdio(false); cin.tie(nullptr); solve(); return 0; }

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 10005;
const int MAXM = 20010;

int head[MAXN], to[MAXM], nxt[MAXM], tot;
int matchL[MAXN], matchR[MAXN];
bool vis[MAXN];
int n;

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
            matchL[u] = v;
            return true;
        }
    }
    return false;
}

void solve() {
    cin >> n;

    for (int i = 0; i < n; ++i) {
        int d;
        cin >> d;
        int x = ((i - d) % n + n) % n;
        int y = (i + d) % n;
        if (x > y) swap(x, y);
        if (y != x) addEdge(i, y);
        addEdge(i, x);
    }

    for (int i = n - 1; i >= 0; --i) {
        memset(vis, 0, sizeof(vis));
        if (!dfs(i)) {
            cout << "No Answer" << '\n';
            return;
        }
    }

    for (int i = 0; i < n; ++i) {
        if (i) cout << ' ';
        cout << matchL[i];
    }
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
