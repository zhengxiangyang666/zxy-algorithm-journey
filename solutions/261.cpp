#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n), b(n);
        for (int i = 0; i < n; i++) cin >> a[i];
        for (int i = 0; i < n; i++) cin >> b[i];
        vector<pair<int, int>> ans; // 存储操作 (类型, 下标)

        // 对 a 冒泡排序 (操作1)
        for (int i = 0; i < n; i++) {
            for (int j = 1; j < n; j++) {
                if (a[j-1] > a[j]) {
                    swap(a[j-1], a[j]);
                    ans.push_back({1, j}); // 注意下标从1开始，此处j是1-indexed位置
                }
            }
        }

        // 对 b 冒泡排序 (操作2)
        for (int i = 0; i < n; i++) {
            for (int j = 1; j < n; j++) {
                if (b[j-1] > b[j]) {
                    swap(b[j-1], b[j]);
                    ans.push_back({2, j});
                }
            }
        }

        // 调整每列使 a[i] < b[i] (操作3)
        for (int i = 0; i < n; i++) {
            if (a[i] > b[i]) {
                swap(a[i], b[i]);
                ans.push_back({3, i+1}); // i+1 转为1-indexed
            }
        }

        // 输出
        cout << ans.size() << '\n';
        for (auto [op, idx] : ans) {
            cout << op << " " << idx << '\n';
        }
    }
    return 0;
}
