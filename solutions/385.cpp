#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m, k;
        cin >> n >> m >> k;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];

        sort(a.begin(), a.end());   // 价格从小到大排序

        int64_t ans = 0;
        int64_t bought = 0;         // 已经购买的总票数，即后续每天每张票的涨价额
        for (int i = 0; i < n && k > 0; ++i) {
            int64_t buy = min(m, k);   // 今天最多买 m 张，但不能超过剩余需求
            ans += buy * (a[i] + bought);
            bought += buy;
            k -= buy;
        }
        cout << ans << '\n';
    }
    return 0;
}
