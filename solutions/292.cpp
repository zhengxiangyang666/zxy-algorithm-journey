#include <bits/stdc++.h>
using namespace std;
using i64 = long long;  
int head[200005], nx[400005], idx = 0, to[400005];
i64 a[200005];           
i64 max_dist[200005];    
i64 min_dist[200005];    
void add(int a, int b) {
    to[++idx] = b;
    nx[idx] = head[a];
    head[a] = idx;
}
void dfs(int u, int f) {
    for (int i = head[u]; i; i = nx[i]) {
        int v = to[i];
        if (v == f) continue;
        max_dist[v] = max(a[v], a[v] - min_dist[u]);
        min_dist[v] = min(a[v], a[v] - max_dist[u]);
        dfs(v, u);
    }
}
void solve() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++) cin >> a[i];
    idx = 0;
    memset(head, 0, sizeof(head));

    for (int i = 0, u, v; i < n - 1; i++) {
        cin >> u >> v;
        add(u, v);
        add(v, u);
    }
    max_dist[1] = a[1];
    min_dist[1] = a[1];
    dfs(1, 0);
    for (int i = 1; i <= n; i++) {
        cout << max_dist[i] << " \n"[i == n];
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
