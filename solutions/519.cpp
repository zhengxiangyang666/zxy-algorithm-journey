#include <bits/stdc++.h>
using namespace std;
const int MAXN = 5e5 + 5;
int n;
int head[MAXN], to[MAXN*2], nxt[MAXN*2], tot;
int dist1[MAXN], dist2[MAXN];
int x, y;
void add(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}
void dfs1(int u, int fa) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        dist1[v] = dist1[u] + 1;
        dfs1(v, u);
    }
}
void dfs2(int u, int fa) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        dist2[v] = dist2[u] + 1;
        dfs2(v, u);
    }
}
int diameter() {
    for (int i = 1; i <= n; ++i) dist1[i] = 0;
    dfs1(1, 0);
    x = 1;
    for (int i = 2; i <= n; ++i)
        if (dist1[i] > dist1[x]) x = i;
    for (int i = 1; i <= n; ++i) dist1[i] = 0;
    dfs1(x, 0);
    y = 1;
    for (int i = 2; i <= n; ++i)
        if (dist1[i] > dist1[y]) y = i;
    for (int i = 1; i <= n; ++i) dist2[i] = 0;
    dfs2(y, 0);
    return dist1[y];
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }
    diameter();
    vector<int> cnt(n + 2, 0);
    for (int i = 1; i <= n; ++i) {
        if (i != y) {
            int mx = max(dist1[i], dist2[i]);
            cnt[mx + 1]++;
        }
    }
    cnt[0] = 1;
    for (int i = 1; i <= n; ++i) {
        cnt[i] += cnt[i - 1];
        cout << cnt[i] << ' ';
    }
    cout << '\n';
    return 0;
}
