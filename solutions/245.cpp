#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tt;
    cin >> tt;
    while (tt--) {
        int n;
        cin >> n;
        vector<ll> a(n + 1); // 1‑indexed
        for (int i = 1; i <= n; ++i) cin >> a[i];

        // 初始交替和：奇数位 +，偶数位 -
        ll init = 0;
        for (int i = 1; i <= n; ++i) {
            if (i & 1) init += a[i];
            else init -= a[i];
        }
        ll ans = init;

        // 同奇偶交换（只增加 cost）
        int max_even = (n % 2 == 0) ? n : n - 1; // 最大偶数下标
        int max_odd  = (n % 2 == 1) ? n : n - 1; // 最大奇数下标
        if (max_even >= 2) ans = max(ans, init + (max_even - 2)); // 最小偶数下标是2
        if (max_odd  >= 1) ans = max(ans, init + (max_odd - 1));  // 最小奇数下标是1

        // 奇偶交换（动态规划）
        ll min_odd = LLONG_MAX / 2;   // 维护奇数 L 的 (L + 2*a[L])
        ll min_even = LLONG_MAX / 2;  // 维护偶数 L 的 (L - 2*a[L])
        for (int i = 1; i <= n; ++i) {
            if (i % 2 == 0) { // 偶数下标
                // 情况 A：偶数 i 作为右端点，与左边奇数交换
                ans = max(ans, init + i + 2 * a[i] - min_odd);
                // 情况 B：偶数 i 作为左端点，供右边奇数使用
                min_even = min(min_even, i - 2 * a[i]);
            } else { // 奇数下标
                // 情况 B：奇数 i 作为右端点，与左边偶数交换
                ans = max(ans, init + i - 2 * a[i] - min_even);
                // 情况 A：奇数 i 作为左端点，供右边偶数使用
                min_odd = min(min_odd, i + 2 * a[i]);
            }
        }

        cout << ans << '\n';
    }
    return 0;
}
