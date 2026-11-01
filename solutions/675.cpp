#include <vector>
#include <algorithm>

class Solution {
private:
    static const int MAXN = 301;
    std::vector<bool> virus;
    std::vector<int> cnts;
    std::vector<int> infect;
    std::vector<int> father;
    std::vector<int> size;

    void build(int n, const std::vector<int>& initial) {
        virus.assign(n, false);
        cnts.assign(n, 0);
        infect.assign(n, -1);
        father.resize(n);
        size.assign(n, 1);
        for (int i = 0; i < n; ++i) father[i] = i;
        for (int i : initial) virus[i] = true;
    }

    int find(int x) {
        if (father[x] != x) {
            father[x] = find(father[x]);
        }
        return father[x];
    }

    void unionSets(int x, int y) {
        int fx = find(x), fy = find(y);
        if (fx != fy) {
            father[fx] = fy;
            size[fy] += size[fx];
        }
    }

public:
    int minMalwareSpread(std::vector<std::vector<int>>& graph, std::vector<int>& initial) {
        int n = graph.size();
        build(n, initial);

        // 合并所有非病毒节点
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (graph[i][j] == 1 && !virus[i] && !virus[j]) {
                    unionSets(i, j);
                }
            }
        }

        // 处理每个病毒节点，标记其相邻集合的感染源
        for (int sick : initial) {
            for (int neighbor = 0; neighbor < n; ++neighbor) {
                if (sick != neighbor && !virus[neighbor] && graph[sick][neighbor] == 1) {
                    int fn = find(neighbor);
                    if (infect[fn] == -1) {
                        infect[fn] = sick;
                    } else if (infect[fn] != -2 && infect[fn] != sick) {
                        infect[fn] = -2;
                    }
                }
            }
        }

        // 统计每个病毒节点能拯救的节点数
        for (int i = 0; i < n; ++i) {
            if (i == find(i) && infect[i] >= 0) {
                cnts[infect[i]] += size[i];
            }
        }

        // 选择最优的病毒节点
        std::sort(initial.begin(), initial.end());
        int ans = initial[0];
        int maxCnt = cnts[ans];
        for (int i : initial) {
            if (cnts[i] > maxCnt) {
                ans = i;
                maxCnt = cnts[i];
            }
        }
        return ans;
    }
};
