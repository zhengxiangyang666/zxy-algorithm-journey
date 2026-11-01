#include <vector>
#include <string>

class Solution {
private:
    static const int MAXN = 301;
    int father[MAXN];
    int sets;

    void build(int n) {
        for (int i = 0; i < n; ++i) {
            father[i] = i;
        }
        sets = n;
    }

    int find(int i) {
        if (i != father[i]) {
            father[i] = find(father[i]);
        }
        return father[i];
    }

    void unionSet(int x, int y) {
        int fx = find(x);
        int fy = find(y);
        if (fx != fy) {
            father[fx] = fy;
            --sets;
        }
    }

public:
    int numSimilarGroups(std::vector<std::string>& strs) {
        int n = strs.size();
        int m = strs[0].size();
        build(n);
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (find(i) != find(j)) {
                    int diff = 0;
                    for (int k = 0; k < m && diff < 3; ++k) {
                        if (strs[i][k] != strs[j][k]) {
                            ++diff;
                        }
                    }
                    if (diff == 0 || diff == 2) {
                        unionSet(i, j);
                    }
                }
            }
        }
        return sets;
    }
};
