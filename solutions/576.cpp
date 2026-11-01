#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const int MAXN = 200005;
int head[MAXN], to[MAXN * 2], nxt[MAXN * 2], tot;
int deg[MAXN], dep[MAXN];
void add(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
    deg[u]++;
}
void dfs(int u, int fa) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        dep[v] = dep[u] + 1;
        dfs(v, u);
    }
}
void solve() {
    int n;
    cin >> n;
    tot = 0;
    for (int i = 1; i <= n; i++) {
        head[i] = 0;
        deg[i] = 0;
        dep[i] = 0;
    }
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }
    dep[1] = 0;
    dfs(1, 0);
    vector<int> ops;
    bool cat = false;
    queue<int> q;
    for (int i = 1; i <= n; i++) {
        if (i != n && deg[i] == 1) q.push(i);
    }
    int remain = n;
    while (!q.empty() && remain > 2) {
        int u = q.front(); q.pop();
        ops.push_back(0);
        cat = !cat;
        if ((dep[u] & 1) == cat) {
            ops.push_back(0);
            cat = !cat;
        }
        ops.push_back(u);
        remain--;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == n) continue;
            deg[v]--;
            if (deg[v] == 1) q.push(v);
        }
    }
    if (cat != (dep[n] & 1)) {
        ops.push_back(0);
    }
    cout << ops.size() << endl;
    for (int x : ops) {
        if (x == 0) cout << "1" << endl;
        else cout << "2 " << x << endl;
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
