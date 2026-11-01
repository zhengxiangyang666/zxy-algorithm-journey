void dfs(int u, int f) {
    sz[u] = 1;
    int maxsub = 0;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != f) {
            dfs(v, u);
            sz[u] += sz[v];
            maxsub = max(maxsub, sz[v]);
        }
    }
    maxsub = max(maxsub, n - sz[u]);
    if (maxsub < best || (maxsub == best && u < center)) {
        best = maxsub;
        center = u;
    }
}

void dfs(int u, int f) {
    sz[u] = 1;
    maxsub[u] = 0;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != f) {
            dfs(v, u);
            sz[u] += sz[v];
            maxsub[u] = max(maxsub[u], sz[v]);
        }
    }
    maxsub[u] = max(maxsub[u], n - sz[u]);
} 
		int centers[2], m = 0;
    for (int i = 1; i <= n; i++) {
        if (maxsub[i] <= n / 2) {
            centers[m++] = i;
        }
    }
