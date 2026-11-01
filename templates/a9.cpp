#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
int head[N], to[N << 1], nxt[N << 1], w[N << 1], tot;
int dist[N], before[N];
void add(int u, int v, int val) {
    to[++tot] = v;
    w[tot] = val;
    nxt[tot] = head[u];
    head[u] = tot;
}
void dfs(int u) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == before[u]) continue;   
        before[v] = u;
        dist[v] = dist[u] + w[e];
        dfs(v);
    }
}
int diameter(int n) {
    fill(before, before + n + 1, 0);
    fill(dist, dist + n + 1, 0);
    before[1] = -1;    
    dfs(1);
    int u = 1;
    for (int i = 2; i <= n; ++i)
        if (dist[i] > dist[u]) u = i;
    fill(before, before + n + 1, 0);
    fill(dist, dist + n + 1, 0);
    before[u] = -1;
    dfs(u);
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        ans = max(ans, dist[i]);
    return ans;
}
int ans; 
int dfs_dp(int u, int fa) {
    int mx1 = 0, mx2 = 0;   
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v == fa) continue;
        int len = dfs_dp(v, u) + w[e];
        if (len > mx1) {
            mx2 = mx1;
            mx1 = len;
        } else if (len > mx2) {
            mx2 = len;
        }
    }
    ans = max(ans, mx1 + mx2);
    return mx1;
}
