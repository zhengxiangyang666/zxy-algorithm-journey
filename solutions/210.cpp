#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];

        // 排序得到正确顺序
        vector<int> b = a;
        sort(b.begin(), b.end());

        // 如果已经有序，输出 -1
        if (a == b) {
            cout << -1 << '\n';
            continue;
        }

        int mn = b[0];      // 全局最小值
        int mx = b.back();  // 全局最大值
        int ans = INT_MAX;

        // 遍历每个位置
        for (int i = 0; i < n; ++i) {
            if (a[i] != b[i]) {   // 只考虑不在正确位置的元素
                // 该元素必须与某个数交换，所需的最小差值至少是它到边界的较大距离
                int need = max(a[i] - mn, mx - a[i]);
                ans = min(ans, need);   // 取所有需要中的最小值
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
