#include <bits/stdc++.h>
using namespace std;

typedef long long i64;
const int N = 200005;

int n, m, cc, ecnt;
int head[N], to[2 * N], nxt[2 * N], w[2 * N];
vector<int> id;
int vis[2 * N];
char good[N];

void add(int u, int v, int c) {
    to[++ecnt] = v;
    w[ecnt] = c;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

void dfsComp(int v, int cid) {
    id[v] = cid;
    for (int e = head[v]; e; e = nxt[e])
        if (id[to[e]] == -1) dfsComp(to[e], cid);
}

bool dfsCyc(int v, int last) {
    vis[2 * v + last] = 1;
    bool res = false;
    for (int e = head[v]; e; e = nxt[e]) {
        int u = to[e], c = w[e];
        if (c == last) continue;
        if (vis[2 * u + c] == 1) res = true;
        else if (vis[2 * u + c] == 0 && dfsCyc(u, c)) res = true;
    }
    vis[2 * v + last] = 2;
    return res;
}

void solve() {
    int t;
    cin >> t;
    while (t--) {
        cin >> n >> m;
        for (int i = 0; i < n; i++) head[i] = 0;
        ecnt = 0;
        for (int i = 0; i < m; i++) {
            int u, v, c;
            cin >> u >> v >> c;
            u--; v--; c--;
            add(u, v, c);
            add(v, u, c);
        }
        id.assign(n, -1);
        cc = 0;
        for (int i = 0; i < n; i++)
            if (id[i] == -1) dfsComp(i, cc++);
        fill(vis, vis + 2 * n, 0);
        fill(good, good + cc, 0);
        for (int i = 0; i < 2 * n; i++)
            if (vis[i] == 0 && dfsCyc(i / 2, i % 2)) good[id[i / 2]] = 1;
        int ans = 0;
        for (int i = 0; i < cc; i++) ans += good[i];
        cout << ans << "\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}
