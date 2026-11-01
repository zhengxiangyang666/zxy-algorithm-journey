#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
using i64 = long long;
void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n), b(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < n; i++) cin >> b[i];
    vector<pair<int, int>> events;
    for (int i = 0; i < n; i++) {
        events.emplace_back(a[i], 1);   // 经过 a[i] 时：好评 -> 负面
        events.emplace_back(b[i], 2);   // 经过 b[i] 时：负面 -> 不买
    }
    sort(events.begin(), events.end());
    i64 ans = 0;
    int cnt = n;   // 当前购买人数
    int bad = 0;   // 当前负面评论人数

    for (int i = 0; i < 2 * n; ) {
        int x = events[i].first;
        // 在当前价格点检查是否合法
        if (bad <= k)
            ans = max(ans, x * 1LL * cnt);
        // 处理所有相同价格的事件
        while (i < 2 * n && events[i].first == x) {
            if (events[i].second == 1)
                bad++;           // 好评变负面
            else { // second == 2
                bad--;           // 负面变不买
                cnt--;           // 购买人数减少
            }
            i++;
        }
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
