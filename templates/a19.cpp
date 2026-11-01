int head[MAXN], nxt[MAXM], to[MAXM];
int dfn[MAXN], low[MAXN], cntd;
bool cutEdge[MAXM];

void tarjan1(int u, int preEdge) {
    dfn[u] = low[u] = ++cntd;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        if ((e ^ 1) == preEdge) continue;
        int v = to[e];
        if (dfn[v] == 0) {
            tarjan1(v, e);
            low[u] = min(low[u], low[v]);
            if (low[v] > dfn[u]) {
                cutEdge[e >> 1] = true;
            }
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
}
