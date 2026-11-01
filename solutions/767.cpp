#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 200005;

int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], cntg;
int n, k, x, y;
bool task[MAXN], target[MAXN], ty[MAXN];
int dep[MAXN];
i64 ans;

void addEdge(int u, int v) {
    to[++cntg] = v;
    nxt[cntg] = head[u];
    head[u] = cntg;
}

void dfs1(int u, int f) {
    target[u] = task[u];
    ty[u] = (u == y);
    dep[u] = (f == 0 ? 0 : dep[f] + 1);
    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i];
        if (v == f) continue;
        dfs1(v, u);
        target[u] |= target[v];
        ty[u] |= ty[v];
    }
}

void dfs2(int u, int f) {
    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i];
        if (v == f) continue;
        dfs2(v, u);
        if (target[v] || ty[v]) {
            ans += (ty[v] ? 1 : 2);
        }
    }
}

void solve() {
    cin >> n >> k;
    cin >> x >> y;
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        task[i] = target[i] = ty[i] = false;
        dep[i] = 0;
    }
    cntg = 0;

    for (int i = 0; i < k; ++i) {
        int a;
        cin >> a;
        task[a] = true;
    }

    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }

    ans = 0;
    dfs1(x, 0);
    dfs2(x, 0);
    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
