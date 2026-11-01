#include <vector>

class Solution {
private:
    std::vector<int> father;
    int cols;
    int sets;

    inline int index(int a, int b) {
        return a * cols + b;
    }

    int find(int i) {
        if (i != father[i]) {
            father[i] = find(father[i]);
        }
        return father[i];
    }

    void unionSet(int a, int b, int c, int d) {
        int fx = find(index(a, b));
        int fy = find(index(c, d));
        if (fx != fy) {
            father[fx] = fy;
            --sets;
        }
    }

public:
    int numIslands(std::vector<std::vector<char>>& board) {
        int n = board.size();
        int m = board[0].size();
        cols = m;
        father.resize(n * m);

        // 初始化并查集
        sets = 0;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (board[i][j] == '1') {
                    int idx = index(i, j);
                    father[idx] = idx;
                    ++sets;
                }
            }
        }

        // 合并相邻的陆地
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (board[i][j] == '1') {
                    if (j > 0 && board[i][j - 1] == '1') {
                        unionSet(i, j, i, j - 1);
                    }
                    if (i > 0 && board[i - 1][j] == '1') {
                        unionSet(i, j, i - 1, j);
                    }
                }
            }
        }

        return sets;
    }
};
