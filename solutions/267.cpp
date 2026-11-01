#include <bits/stdc++.h>
using namespace std;

// 检查能否做出 x 个 A 型显示和 y 个 B 型显示
bool check(int x, int y, vector<int> cnt) {
    // 步骤1: 小时十位
    if (cnt[0] < x || cnt[1] < y) return false;
    cnt[0] -= x;
    cnt[1] -= y;

    // 步骤2: B 型的小时个位 (需要 y 个 0 或 1)
    int need = y;
    int take0 = min(cnt[0], need);
    cnt[0] -= take0;
    need -= take0;
    if (need > 0) {
        int take1 = min(cnt[1], need);
        cnt[1] -= take1;
        need -= take1;
    }
    if (need > 0) return false;

    // 步骤3: 分钟十位 (0~5), 共 x+y 个
    int needM10 = x + y;
    for (int d = 0; d <= 5; ++d) {
        int take = min(cnt[d], needM10);
        cnt[d] -= take;
        needM10 -= take;
        if (needM10 == 0) break;
    }
    if (needM10 > 0) return false;

    // 步骤4: 剩余位置 (A型小时个位 x个 + 所有分钟个位 x+y个 = 2x+y个)
    int needLast = 2 * x + y;
    int total = 0;
    for (int d = 0; d <= 9; ++d) total += cnt[d];
    return total >= needLast;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        string s;
        cin >> n >> s;
        vector<int> cnt(10, 0);
        for (char c : s) cnt[c - '0']++;

        int ans = 0;
        int maxX = min(cnt[0], n / 4);
        for (int x = 0; x <= maxX; ++x) {
            int lo = 0, hi = n; // y 的上界设 n 足够
            int bestY = -1;
            while (lo <= hi) {
                int mid = (lo + hi) / 2;
                if (check(x, mid, cnt)) {
                    bestY = mid;
                    lo = mid + 1;
                } else {
                    hi = mid - 1;
                }
            }
            if (bestY != -1) ans = max(ans, x + bestY);
        }
        cout << ans << '\n';
    }
    return 0;
}
