#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, x;
    cin >> n >> x;
    vector<int> a(n + 1);
    int pos_x = -1; // x 当前所在下标
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        if (a[i] == x) pos_x = i;
    }

    // 模拟二分查找，记录需要的交换
    vector<pair<int, int>> ops; // 存放交换对 (i, j)
    int l = 1, r = n + 1;
    // 注意：在模拟过程中，我们实际交换数组 a 的内容，以便后续比较正确
    // 但最终输出的是所有交换对，这些交换在实际运行二分前一次性执行
    while (r - l > 1) {
        int m = (l + r) / 2;
        if (a[m] == x) {
            // 将 x 临时移到位置 1（永远不被比较）
            ops.emplace_back(1, m);
            swap(a[1], a[m]);
            pos_x = 1; // x 现在在位置 1
        }
        if (a[m] <= x) l = m;
        else r = m;
    }
    // 最后把 x 放到最终位置 l
    if (pos_x != l) {
        ops.emplace_back(pos_x, l);
    }

    // 输出结果
    cout << ops.size() << '\n';
    for (auto [i, j] : ops) {
        cout << i << ' ' << j << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
