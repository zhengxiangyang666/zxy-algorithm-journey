#include <bits/stdc++.h>
using namespace std;
int t, n, m, k;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    cin >> t;
    while (t--) {
        cin >> n >> m >> k;

        // 预处理：当 m 是 k 的倍数时，奇数行需要整体偏移 1
        bool shiftOddRows = (m % k == 0);
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= m; ++j) {
                // 1. 计算当前格子在一维序列中的原始位置（从 1 开始）
                int rawPos = (i - 1) * m + j;

                // 2. 根据条件决定是否偏移
                if ((i & 1) && shiftOddRows) {   // i 为奇数且 m 是 k 的倍数
                    rawPos += 1;                 // 整体后移一位
                }

                // 3. 对 k 取模，并将余数 0 映射为 k（即输出 1 ~ k）
                int val = rawPos % k;
                if (val == 0) val = k;

                // 4. 输出
                cout << val << ' ';
            }
            cout << '\n';
        }
    }

    return 0;
}
