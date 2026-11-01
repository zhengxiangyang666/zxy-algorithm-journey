#include <bits/stdc++.h>
using namespace std;

// 计算最大重叠次数
// segs: 线段列表, m: 数组长度, skipL: 是否跳过左端点为1的线段, skipR: 是否跳过右端点为m的线段
int calc(const vector<pair<int,int>>& segs, int m, bool skipL, bool skipR) {
    vector<pair<int,int>> ev; // 事件: (位置, 变化量)
    for (auto& [l, r] : segs) {
        if (skipL && l == 1) continue;   // 排除覆盖位置1的线段
        if (skipR && r == m) continue;   // 排除覆盖位置m的线段
        ev.emplace_back(l, 1);           // 区间开始，覆盖数+1
        ev.emplace_back(r + 1, -1);      // 区间结束的下一个位置，覆盖数-1
    }
    sort(ev.begin(), ev.end());
    int cur = 0, ans = 0;
    for (auto& [_, d] : ev) {
        cur += d;
        ans = max(ans, cur);
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<pair<int,int>> segs(n);
        for (int i = 0; i < n; ++i) cin >> segs[i].first >> segs[i].second;
        // 情况1：排除包含1的线段 → 最小值在位置1为0
        int a = calc(segs, m, true, false);
        // 情况2：排除包含m的线段 → 最小值在位置m为0
        int b = calc(segs, m, false, true);
        cout << max(a, b) << '\n';
    }
    return 0;
}
