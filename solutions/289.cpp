#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> d(n);
    for (int i = 0; i < n; ++i) cin >> d[i];
    vector<int> l(n), r(n);
    for (int i = 0; i < n; ++i) cin >> l[i] >> r[i];

    // step_low[i] 和 step_high[i] 表示通过第 i 个障碍物后的区间 [low, low+high]
    // i = 0 表示初始状态（地面）
    vector<int> step_low(n + 1), step_high(n + 1);
    step_low[0] = 0;
    step_high[0] = 0;

    int cur = 0, high = 0;  // 当前区间 [cur, cur+high]
    for (int i = 1; i <= n; ++i) {
        int idx = i - 1;      // 当前障碍物的下标
        // 根据 d[idx] 更新区间
        if (d[idx] == 1) {
            cur += 1;          // 最小和最大都 +1
            // high 不变
        } else if (d[idx] == 0) {
            // cur 不变，high 不变
        } else { // d[idx] == -1
            high += 1;         // 最大可以 +1，最小不变
        }

        // 与障碍物区间 [l[idx], r[idx]] 取交
        if (cur > r[idx]) {
            cout << -1 << '\n';
            return;
        }
        if (cur < l[idx]) {
            int delta = l[idx] - cur;
            if (delta > high) {
                cout << -1 << '\n';
                return;
            }
            cur = l[idx];
            high -= delta;
        }
        if (cur + high > r[idx]) {
            high = r[idx] - cur;
        }

        // 存储通过本障碍物后的状态
        step_low[i] = cur;
        step_high[i] = high;
    }

    // 逆向构造答案
    vector<int> ans(n);
    int cur_h = step_low[n];      // 最终高度取区间最小值（也可以取任意值，但取最小保证构造成功）
    for (int i = n; i >= 1; --i) {
        int idx = i - 1;
        int prev_low = step_low[i - 1];
        int prev_high = step_high[i - 1];
        int prev_up = prev_low + prev_high;   // 前一步的最大高度

        if (d[idx] != -1) {
            ans[idx] = d[idx];
            cur_h -= d[idx];      // 逆向减去变化量
        } else {
            // 优先选择 0（不上升）：检查当前高度 cur_h 是否在前一步区间内
            if (cur_h >= prev_low && cur_h <= prev_up) {
                ans[idx] = 0;
                // cur_h 不变
            } else {
                ans[idx] = 1;
                cur_h -= 1;       // 逆向减去上升的 1
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        cout << ans[i] << " \n"[i == n - 1];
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

void solve() {
    int n;
    cin >> n;
    vector<int> d(n);
    for (auto &x : d) cin >> x;          // 读入 d 数组，-1 表示未知
    vector<int> l(n), r(n);
    for (int i = 0; i < n; ++i) cin >> l[i] >> r[i]; // 读入每个障碍的区间

    int left = 0;                         // 当前已确定的高度（即已确定的上升次数之和）
    vector<int> last;                     // 栈，存储未知位置的下标（后进先出）
    for (int i = 0; i < n; ++i) {
        if (d[i] == -1) {
            last.push_back(i);            // 未知位置入栈
        } else {
            left += d[i];                 // 已知值累加到高度
        }

        // 下界调整：当前高度不足 l[i]
        while (left < l[i]) {
            if (last.empty()) {           // 没有未知可用来提升高度
                cout << -1 << '\n';
                return;
            }
            // 将最近的一个未知（栈顶）设为 1（上升）
            d[last.back()] = 1;
            ++left;                       // 高度 +1
            last.pop_back();              // 该位置已确定，出栈
        }

        // 上界调整：即使所有未知都填 1，最大可能高度也超过 r[i]
        while (left + (int)last.size() > r[i]) {
            if (last.empty()) {
                cout << -1 << '\n';
                return;
            }
            // 将最近的一个未知（栈顶）设为 0（不上升）
            d[last.back()] = 0;
            last.pop_back();              // 出栈，left 不变（因为设为 0 不增加高度）
        }
    }

    // 所有障碍处理完后，栈中剩余的未知位置可以全部设为 0
    for (int idx : last) d[idx] = 0;

    // 输出恢复后的 d 数组
    for (int i = 0; i < n; ++i) {
        cout << d[i] << " \n"[i == n-1];
    }
}
