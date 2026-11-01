int head[MAXN], to[MAXM], nxt[MAXM], tot;
int deg[MAXN], layer[MAXN];
void add(int u, int v) { to[++tot] = v; nxt[tot] = head[u]; head[u] = tot; }
void topo(int n) {
    queue<int> q;
    for (int i = 1; i <= n; i++) if (deg[i] <= 1) { layer[i] = 1; q.push(i); }
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (layer[v] == 0) {
                deg[v]--;
                if (deg[v] == 1) { layer[v] = layer[u] + 1; q.push(v); }
            }
        }
    }
}
