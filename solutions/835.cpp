#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;
const int MAXM = 400005;
const int INF = 1e9;

int n;
int a[MAXN];
int head[MAXN], to[MAXM], nxt[MAXM], tot;
int dist0[MAXN], dist1[MAXN];
bool vis0[MAXN], vis1[MAXN];

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];

    // 清空链式前向星
    tot = 0;
    for (int i = 1; i <= n; ++i) head[i] = 0;

    // 建反图
    for (int i = 1; i <= n; ++i) {
        int l = i - a[i];
        if (l >= 1) addEdge(l, i);
        int r = i + a[i];
        if (r <= n) addEdge(r, i);
    }

    for (int i = 1; i <= n; ++i) {
        dist0[i] = dist1[i] = INF;
        vis0[i] = vis1[i] = false;
    }

    queue<int> q;

    // BFS 从偶数值出发
    for (int i = 1; i <= n; ++i) {
        if ((a[i] & 1) == 0) {
            dist0[i] = 0;
            vis0[i] = true;
            q.push(i);
        }
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (!vis0[v]) {
                vis0[v] = true;
                dist0[v] = dist0[u] + 1;
                q.push(v);
            }
        }
    }

    // BFS 从奇数值出发
    for (int i = 1; i <= n; ++i) {
        if (a[i] & 1) {
            dist1[i] = 0;
            vis1[i] = true;
            q.push(i);
        }
    }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (!vis1[v]) {
                vis1[v] = true;
                dist1[v] = dist1[u] + 1;
                q.push(v);
            }
        }
    }

    for (int i = 1; i <= n; ++i) {
        if ((a[i] & 1) == 0) {
            cout << (vis1[i] ? dist1[i] : -1);
        } else {
            cout << (vis0[i] ? dist0[i] : -1);
        }
        if (i < n) cout << ' ';
        else cout << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
