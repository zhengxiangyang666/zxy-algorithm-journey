#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 2005;
const int MAXM = 2 * MAXN;   // 最多 2*(n-1) 条边

int n;
int a[MAXN], b[MAXN];
int head[MAXN], nxt[MAXM], to[MAXM], tot;
int dfn[MAXN], low[MAXN], cntd;
int sta[MAXN], top;
int belong[MAXN], sccCnt;
bool inStack[MAXN];
int indeg[MAXN];

struct Node {
    int val, id;
};

bool cmp(const Node& x, const Node& y) {
    return x.val > y.val;   // 降序
}

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void tarjan(int u) {
    dfn[u] = low[u] = ++cntd;
    sta[++top] = u;
    inStack[u] = true;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (!dfn[v]) {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (inStack[v]) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (dfn[u] == low[u]) {
        ++sccCnt;
        int v;
        do {
            v = sta[top--];
            inStack[v] = false;
            belong[v] = sccCnt;
        } while (v != u);
    }
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= n; ++i) cin >> b[i];

    // 清空邻接表
    tot = 0;
    for (int i = 1; i <= n; ++i) head[i] = 0;

    // 按 a 降序建相邻边
    vector<Node> va, vb;
    va.resize(n);
    vb.resize(n);
    for (int i = 1; i <= n; ++i) {
        va[i-1] = {a[i], i};
        vb[i-1] = {b[i], i};
    }
    sort(va.begin(), va.end(), cmp);
    sort(vb.begin(), vb.end(), cmp);

    for (int i = 0; i < n - 1; ++i) {
        if (va[i].val > va[i+1].val)
            addEdge(va[i].id, va[i+1].id);
        if (vb[i].val > vb[i+1].val)
            addEdge(vb[i].id, vb[i+1].id);
    }

    // Tarjan
    cntd = top = sccCnt = 0;
    for (int i = 1; i <= n; ++i) {
        dfn[i] = low[i] = 0;
        belong[i] = 0;
        inStack[i] = false;
    }
    for (int i = 1; i <= n; ++i)
        if (!dfn[i]) tarjan(i);

    // 计算缩点后的入度
    for (int i = 1; i <= sccCnt; ++i) indeg[i] = 0;
    for (int u = 1; u <= n; ++u) {
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (belong[u] != belong[v]) {
                indeg[belong[v]]++;
            }
        }
    }

    // 输出
    for (int i = 1; i <= n; ++i) {
        cout << (indeg[belong[i]] == 0 ? 1 : 0);
        if (i < n) cout << ' ';
        else cout << '\n';
    }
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
