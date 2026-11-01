#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MAXN = 500005;

int n;
int t[MAXN];          // 目标企鹅
int d[MAXN];          // 方向：1 表示向右，-1 表示向左
i64 x[MAXN];          // 坐标
i64 stopTime[MAXN];   // 停止时间

// 反图（谁在追我）：用于从环向外DFS扩散树
int head[MAXN], to[MAXN], nxt[MAXN], ecnt;

// 找环用的标记数组
int vis[MAXN];
// 记录当前环上的所有节点
int cyc[MAXN];

// 建反图
void addEdge(int u, int v) {
    to[++ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

// DFS：从已算出答案的节点出发，向外扩散树上的节点
void dfs(int u) {
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e]; // v 是追 u 的企鹅
        if (stopTime[v] != -1) continue; // 已经算过，跳过

        i64 res = llabs(x[v] - x[u]);    // v 追 u 的初始距离
        int dirV = (x[v] < x[u]) ? 1 : -1; // v 的方向

        if (dirV == d[u]) {
            // 同向：必须等 u 停下，v 再独自跑完
            stopTime[v] = stopTime[u] + 2 * res;
        } else {
            // 相向：u 没提前停，则正常相遇；u 提前停了，v 就得独自追
            stopTime[v] = (stopTime[u] >= res) ? res : 2 * res - stopTime[u];
        }
        dfs(v); // 继续向外扩散
    }
}

void solve() {
    cin >> n;

    // 多组数据或初始化
    ecnt = 0;
    for (int i = 1; i <= n; ++i) {
        head[i] = 0;
        stopTime[i] = -1;
        vis[i] = 0;
    }

    // 【重要】题目样例输入顺序：先目标 t，后坐标 x
    for (int i = 1; i <= n; ++i) cin >> t[i];
    for (int i = 1; i <= n; ++i) cin >> x[i];

    // 建反图，并预处理方向
    for (int i = 1; i <= n; ++i) {
        addEdge(t[i], i);
        d[i] = (x[i] < x[t[i]]) ? 1 : -1;
    }

    // ================= 第一步：找环 =================
    for (int s = 1; s <= n; ++s) {
        if (vis[s]) continue;
        int u = s;
        while (!vis[u]) {
            vis[u] = s;
            u = t[u];
        }
        // 发现了一个新环
        if (vis[u] != s) continue;

        // 提取环上的所有节点
        int m = 0;
        for (int v = u; ; v = t[v]) {
            cyc[m++] = v;
            if (t[v] == u) break;
        }

        // ================= 第二步：找环上的“种子”（最小相向对） =================
        i64 best = LLONG_MAX;
        int idx = -1;
        for (int i = 0; i < m; ++i) {
            int a = cyc[i], b = cyc[(i + 1) % m];
            if (d[a] != d[b]) { // 相向而行
                i64 dist = llabs(x[a] - x[b]);
                if (dist < best) {
                    best = dist;
                    idx = i;
                }
            }
        }
        // 破环点：最早停下的那个追人者
        stopTime[cyc[idx]] = best;

        // ================= 第三步：倒推环上剩下的点 =================
        for (int k = 1; k < m; ++k) {
            int i2 = (idx - k + m) % m; // 倒着走
            int cur = cyc[i2], y = cyc[(i2 + 1) % m];
            i64 res = llabs(x[cur] - x[y]);

            if (d[cur] != d[y]) {
                // 相向
                stopTime[cur] = (stopTime[y] >= res) ? res : 2 * res - stopTime[y];
            } else {
                // 同向
                stopTime[cur] = 2 * res + stopTime[y];
            }
        }
    }

    // ================= 第四步：从环向外DFS扩散树 =================
    for (int i = 1; i <= n; ++i) {
        if (stopTime[i] != -1) dfs(i);
    }

    // ================= 输出答案 =================
    for (int i = 1; i <= n; ++i) {
        cout << stopTime[i];
        if (i < n) cout << ' ';
        else cout << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
