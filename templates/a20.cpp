const int MAXN = 100005;
const int MAXM = 200005;
int n, m;
int head[MAXN], to[MAXM << 1], nxt[MAXM << 1], tot = 1; // 边从1开始
int dfn[MAXN], low[MAXN], cntd;
int sta[MAXN], top;
int belong[MAXN];          
int ebccCnt;               
int eu[MAXM], ev[MAXM];
int thead[MAXN], tto[MAXM << 1], tnxt[MAXM << 1], ttot = 1;

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void addTreeEdge(int u, int v) {
    tto[++ttot] = v;
    tnxt[ttot] = thead[u];
    thead[u] = ttot;
}

void tarjan(int u, int preEdge) {
    dfn[u] = low[u] = ++cntd;
    sta[++top] = u;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (e == (preEdge ^ 1)) continue;  // 跳过反向边
        if (!dfn[v]) {
            tarjan(v, e);
            low[u] = min(low[u], low[v]);
        } else {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (dfn[u] == low[u]) {
        ++ebccCnt;
        int pop;
        do {
            pop = sta[top--];
            belong[pop] = ebccCnt;
        } while (pop != u);
    }
}

// 缩点，构建边双连通分量之间的树（原桥边）
void condense() {
    // 重置缩点图的邻接表
    ttot = 1;
    for (int i = 1; i <= ebccCnt; i++) {
        thead[i] = 0;
    }
    for (int i = 1; i <= m; i++) {
        int e1 = belong[eu[i]];
        int e2 = belong[ev[i]];
        if (e1 != e2) {
            addTreeEdge(e1, e2);
            addTreeEdge(e2, e1);
        }
    }
}

// 使用示例（在 solve 中调用）
void solve() {
    cin >> n >> m;
    // 初始化
    tot = 1;
    cntd = 0;
    top = 0;
    ebccCnt = 0;
    for (int i = 1; i <= n; i++) {
        head[i] = 0;
        dfn[i] = low[i] = 0;
    }

    for (int i = 1; i <= m; i++) {
        cin >> eu[i] >> ev[i];
        addEdge(eu[i], ev[i]);
        addEdge(ev[i], eu[i]);
    }

    // 图可能不连通，对所有未访问节点做 Tarjan
    for (int i = 1; i <= n; i++) {
        if (!dfn[i]) tarjan(i, 0);
    }

    // 缩点
    condense();

    // 此时 ebccCnt 为边双数量，belong[u] 为节点 u 的边双编号
    // 缩点后的树以 thead / tto / tnxt 存储，节点编号 1..ebccCnt
    cout << "Number of edge-biconnected components: " << ebccCnt << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}

#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 100005;
const int MAXM = 200005;

int n, m;
int head[MAXN], to[MAXM << 1], nxt[MAXM << 1], tot = 1; // 有向边编号从1开始
int dfn[MAXN], low[MAXN], cntd;
int estk[MAXM << 1], etop;        // 边栈，存放有向边编号
int edgeBelong[MAXM << 1];        // 每条有向边所属的边双编号
int ebccCnt;                      // 边双数量

// 原始边端点（用于后续缩点）
int eu[MAXM], ev[MAXM];

void addEdge(int u, int v) {
    to[++tot] = v;
    nxt[tot] = head[u];
    head[u] = tot;
}

void tarjan(int u, int preEdge) {
    dfn[u] = low[u] = ++cntd;
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (e == (preEdge ^ 1)) continue;    // 跳过反向边
        if (!dfn[v]) {
            estk[++etop] = e;                // 树边入栈
            tarjan(v, e);
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u]) {          // 发现一个边双
                ++ebccCnt;
                while (true) {
                    int id = estk[etop--];
                    edgeBelong[id] = ebccCnt;
                    if (id == e) break;
                }
            }
        } else if (dfn[v] < dfn[u]) {        // 回边
            estk[++etop] = e;
            low[u] = min(low[u], dfn[v]);
        }
    }
}

void solve() {
    cin >> n >> m;
    // 初始化
    tot = 1;
    cntd = 0;
    etop = 0;
    ebccCnt = 0;
    for (int i = 1; i <= n; i++) {
        head[i] = 0;
        dfn[i] = low[i] = 0;
    }
    for (int i = 0; i <= 2 * m + 5; i++) {
        edgeBelong[i] = 0;
    }

    for (int i = 1; i <= m; i++) {
        cin >> eu[i] >> ev[i];
        addEdge(eu[i], ev[i]);
        addEdge(ev[i], eu[i]);
    }

    for (int i = 1; i <= n; i++) {
        if (!dfn[i]) tarjan(i, 0);
    }

    // 输出结果（示例）
    cout << "边双连通分量个数: " << ebccCnt << endl;
    for (int e = 2; e <= tot; e += 2) { // 每条无向边只输出一次
        int u = to[e ^ 1], v = to[e];
        int b1 = edgeBelong[e], b2 = edgeBelong[e ^ 1];
        cout << "边 (" << u << "," << v << ") 属于边双: " << b1 << " (反向边同属: " << b2 << ")" << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
