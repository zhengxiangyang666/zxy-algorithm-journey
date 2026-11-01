const int MAXN = 10005;
const int MAXM = 50005;
int head[MAXN], to[MAXM], nxt[MAXM], tot;
int dfn[MAXN], low[MAXN], cntd;
int sta[MAXN], top;
int belong[MAXN], sccCnt;
int sccSiz[MAXN];
void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}
void tarjan(int u) {
    dfn[u] = low[u] = ++cntd;
    sta[++top] = u;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (!dfn[v]) {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (belong[v] == 0) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (dfn[u] == low[u]) {
        ++sccCnt;
        int pop;
        do {
            pop = sta[top--];
            belong[pop] = sccCnt;
            ++sccSiz[sccCnt];
        } while (pop != u);
    }
}
    tot = 0;
    cntd = 0;
    top = 0;
    sccCnt = 0;
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        dfn[i] = low[i] = 0;
        belong[i] = 0;
        sccSiz[i] = 0;
   }
