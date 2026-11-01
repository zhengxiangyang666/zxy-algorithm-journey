const int INF = 1e9;
// 返回最小环的边权和，若无环则返回 INF
int floyd_min_cycle(int n, const vector<vector<int>>& graph) {
    // graph 为 n x n 邻接矩阵，graph[i][j] = 边权（不存在为 INF，i==j 为 0）
    vector<vector<int>> dist = graph;  // 最短路矩阵副本
    int ans = INF;
    for (int k = 0; k < n; ++k) {
        // 以 k 作为当前最大编号节点，枚举 i < k, j < k 且 i < j
        for (int i = 0; i < k; ++i) {
            for (int j = i + 1; j < k; ++j) {
                // 环 i -> k -> j -> (路径) -> i
                if (graph[i][k] < INF && graph[k][j] < INF && dist[i][j] < INF) {
                    ans = min(ans, dist[i][j] + graph[i][k] + graph[k][j]);
                }
            }
        }
        // 标准 Floyd 最短路更新
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (dist[i][k] < INF && dist[k][j] < INF) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
    }
    return ans;
}
