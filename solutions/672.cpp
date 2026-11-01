#include <vector>
#include <unordered_map>

class Solution {
private:
    std::unordered_map<int, int> rowFirst;
    std::unordered_map<int, int> colFirst;
    std::vector<int> father;
    int sets;

    void build(int n) {
        rowFirst.clear();
        colFirst.clear();
        father.resize(n);
        for (int i = 0; i < n; ++i) {
            father[i] = i;
        }
        sets = n;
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
            --sets;
        }
    }

public:
    int removeStones(std::vector<std::vector<int>>& stones) {
        int n = stones.size();
        build(n);
        for (int i = 0; i < n; ++i) {
            int row = stones[i][0];
            int col = stones[i][1];
            auto itRow = rowFirst.find(row);
            if (itRow == rowFirst.end()) {
                rowFirst[row] = i;
            } else {
                unionSet(i, itRow->second);
            }
            auto itCol = colFirst.find(col);
            if (itCol == colFirst.end()) {
                colFirst[col] = i;
            } else {
                unionSet(i, itCol->second);
            }
        }
        return n - sets;
    }
};
