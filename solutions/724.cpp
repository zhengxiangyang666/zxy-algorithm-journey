#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 290001;

int T, n, rt;
int head[MAXN], to[MAXN], nxt[MAXN], tot;
int kl, kr;

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void dfs(int u) {
    if (u && u != n + 1) cout << u << ' ';
    // 先输出所有叶子节点
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (head[v] == 0) cout << v << ' ';
    }
    // 再递归非叶子节点
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (head[v] != 0) dfs(v);
    }
}

void solve() {
    cin >> n;
    kl = 0;
    kr = n;
    tot = 0;
    for (int i = 0; i <= n + 1; ++i) head[i] = 0;

    for (int i = 1; i <= n; ++i) {
        int b;
        cin >> b;
        if (b == 0 || b == n + 1) rt = b;
        addEdge(b, i);
        kl = max(kl, min(i, b));
        kr = min(kr, max(i, b) + 1);
    }

    cout << kl << endl;
    dfs(rt);
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> T;
    while (T--) {
        solve();
    }
    return 0;
}
