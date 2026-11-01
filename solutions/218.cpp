#include <iostream>
#include <queue>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, k;
        cin >> n >> k;

        // 大根堆，存放 q 值（从大到小）
        priority_queue<int> qMax;
        // 小根堆，存放 r 值（从小到大）
        priority_queue<int, vector<int>, greater<int>> rMin;

        for (int i = 0; i < n; ++i) {
            int x;
            cin >> x;
            qMax.push(x);
        }
        for (int i = 0; i < n; ++i) {
            int x;
            cin >> x;
            rMin.push(x);
        }

        int ans = 0;
        while (!qMax.empty() && !rMin.empty()) {
            int q = qMax.top();      // 当前最大的 q
            int r = rMin.top();      // 当前最小的 r
            int y = r + 1;
            int x = q * y + r;

            if (y > k) break;        // 后续 r 只会更大，y 更大，不可能合法
            qMax.pop();              // 无论是否匹配，这个 q 都尝试过了

            if (x > k) continue;     // 这个 q 无法与当前 r 配对，丢弃它
            // 合法配对
            rMin.pop();
            ++ans;
        }

        cout << ans << '\n';
    }
    return 0;
}
