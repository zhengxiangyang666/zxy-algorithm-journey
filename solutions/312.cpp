#include <bits/stdc++.h>
using namespace std;
const int MOD = 998244353;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);   // 加速输入输出

    int t;
    cin >> t;           // 测试用例数量
    while (t--) {
        int n;
        cin >> n;       // 当前树的大小

        // 父节点数组，下标从 1 开始，parent[1] 未使用（或为 0）
        vector<int> parent(n + 1);
        // 深度数组
        vector<int> depth(n + 1, 0);

        // 读入节点 2..n 的父节点
        for (int i = 2; i <= n; ++i) {
            cin >> parent[i];
            // 利用父节点的深度计算当前节点的深度
            depth[i] = depth[parent[i]] + 1;
        }

        // 找出最大深度，用于分配层数组
        int maxDepth = 0;
        for (int i = 1; i <= n; ++i)
            maxDepth = max(maxDepth, depth[i]);

        // 按深度分组，layers[d] 存放所有深度为 d 的顶点编号
        vector<vector<int>> layers(maxDepth + 1);
        for (int i = 1; i <= n; ++i)
            layers[depth[i]].push_back(i);

        // dp[v] : 以 v 结尾的合法序列个数
        vector<int> dp(n + 1, 0);
        // tot[d] : 深度为 d 的所有顶点的 dp 值之和
        vector<int> tot(maxDepth + 1, 0);

        // 初始化：根节点本身构成一个合法序列 [1]
        dp[1] = 1;
        tot[0] = 1;     // 深度 0 只有根，总和为 1

        // 按深度从小到大处理
        for (int d = 1; d <= maxDepth; ++d) {
            for (int v : layers[d]) {
                int p = parent[v];          // 父节点（一定深度为 d-1）
                // 计算 dp[v]
                if (p == 1) {
                    // 父节点是根：根是合法前驱，不需要减去 dp[根]
                    dp[v] = tot[d - 1];
                }
                else {
                    // 父节点不是根，必须减去父节点的 dp 值（因为相邻）
                    dp[v] = (tot[d - 1] - dp[p] + MOD) % MOD;
                }
                // 将当前 dp[v] 累加到本层的总和 tot[d] 中
                tot[d] = (tot[d] + dp[v]) % MOD;
            }
        }

        // 答案 = 所有 dp[v] 之和，即所有合法序列的数量
        int ans = 0;
        for (int i = 1; i <= n; ++i)
            ans = (ans + dp[i]) % MOD;
        cout << ans << '\n';
    }
    return 0;
}
