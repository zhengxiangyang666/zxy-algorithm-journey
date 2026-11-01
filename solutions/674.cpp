#include <vector>
#include <algorithm>
#include <functional>

class Solution {
private:
    std::vector<int> father;
    std::vector<int> maxcnt;

    void build(int n) {
        father.resize(n);
        maxcnt.resize(n);
        for (int i = 0; i < n; ++i) {
            father[i] = i;
            maxcnt[i] = 1;
        }
    }

    int find(int x) {
        if (father[x] != x) {
            father[x] = find(father[x]);
        }
        return father[x];
    }

    int unionSets(int x, int y, const std::vector<int>& vals) {
        int fx = find(x);
        int fy = find(y);
        int path = 0;
        if (vals[fx] > vals[fy]) {
            father[fy] = fx;
        } else if (vals[fx] < vals[fy]) {
            father[fx] = fy;
        } else {
            path = maxcnt[fx] * maxcnt[fy];
            father[fy] = fx;
            maxcnt[fx] += maxcnt[fy];
        }
        return path;
    }

public:
    int numberOfGoodPaths(std::vector<int>& vals, std::vector<std::vector<int>>& edges) {
        int n = vals.size();
        build(n);
        int ans = n; // 每个节点自身是一条好路径

        // 按边两端点的较大值排序
        std::sort(edges.begin(), edges.end(),
                  [&vals](const std::vector<int>& a, const std::vector<int>& b) {
                      return std::max(vals[a[0]], vals[a[1]]) < std::max(vals[b[0]], vals[b[1]]);
                  });

        for (const auto& edge : edges) {
            ans += unionSets(edge[0], edge[1], vals);
        }
        return ans;
    }
};
