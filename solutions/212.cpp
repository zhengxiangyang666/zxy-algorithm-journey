#include <bits/stdc++.h>
using namespace std;

const int N = 200010;
int head[N], to[N*2], nxt[N*2], cnt;
int depth[N], cntDepth[N], childCnt[N];
int n;

void add(int u, int v) {
    to[++cnt] = v;
    nxt[cnt] = head[u];
    head[u] = cnt;
}

void dfs(int u, int fa) {
    depth[u] = depth[fa] + 1;      // 当前节点深度
    cntDepth[depth[u]]++;          // 统计该深度的节点数
    childCnt[u] = 0;               // 初始化子节点计数
    for (int i = head[u]; i; i = nxt[i]) {
        int v = to[i];
        if (v == fa) continue;
        childCnt[u]++;             // 统计直接子节点
        dfs(v, u);                 // 递归子节点
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        cin >> n;
        // 重置邻接表
        cnt = 0;
        for (int i = 1; i <= n; ++i) head[i] = 0;
        for (int i = 1; i < n; ++i) {
            int u, v;
            cin >> u >> v;
            add(u, v);
            add(v, u);
        }
        // 初始化深度和计数数组
        depth[0] = -1;               // 哨兵，使根节点深度为0
        for (int i = 0; i <= n; ++i) cntDepth[i] = 0;
        dfs(1, 0);
        int ans = 0;
        for (int i = 0; i <= n; ++i) ans = max(ans, cntDepth[i]);   // 最大层节点数
        for (int i = 1; i <= n; ++i) ans = max(ans, childCnt[i] + 1); // 最大(子节点数+1)
        cout << ans << '\n';
    }
    return 0;
}
