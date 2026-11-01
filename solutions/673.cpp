#include <vector>
#include <algorithm>
#include <functional>

class Solution {
private:
    std::vector<int> father;
    std::vector<bool> secret;

    void build(int n, int first) {
        father.resize(n);
        secret.assign(n, false);
        for (int i = 0; i < n; ++i) {
            father[i] = i;
        }
        father[first] = 0;
        secret[0] = true;
    }

    int find(int x) {
        if (father[x] != x) {
            father[x] = find(father[x]);
        }
        return father[x];
    }

    void unionSet(int x, int y) {
        int fx = find(x);
        int fy = find(y);
        if (fx != fy) {
            father[fx] = fy;
            secret[fy] = secret[fy] || secret[fx];
        }
    }

public:
    std::vector<int> findAllPeople(int n, std::vector<std::vector<int>>& meetings, int firstPerson) {
        build(n, firstPerson);
        // 按时间排序
        std::sort(meetings.begin(), meetings.end(),
                  [](const std::vector<int>& a, const std::vector<int>& b) {
                      return a[2] < b[2];
                  });

        int m = meetings.size();
        for (int l = 0, r; l < m; ) {
            r = l;
            while (r + 1 < m && meetings[l][2] == meetings[r + 1][2]) {
                ++r;
            }
            // 当前时间段的会议区间 [l, r]
            // 先合并该时间段的所有会议
            for (int i = l; i <= r; ++i) {
                unionSet(meetings[i][0], meetings[i][1]);
            }
            // 将没有秘密的专家从并查集中分离
            for (int i = l; i <= r; ++i) {
                int a = meetings[i][0];
                int b = meetings[i][1];
                if (!secret[find(a)]) {
                    father[a] = a;
                }
                if (!secret[find(b)]) {
                    father[b] = b;
                }
            }
            l = r + 1;
        }

        std::vector<int> ans;
        for (int i = 0; i < n; ++i) {
            if (secret[find(i)]) {
                ans.push_back(i);
            }
        }
        return ans;
    }
};

