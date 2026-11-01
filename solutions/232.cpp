#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        vector<ll> a(n + 1), b(n + 1);
        for (int i = 1; i <= n; ++i) cin >> a[i];
        for (int i = 1; i <= n; ++i) cin >> b[i];

        // 原数组的最大子段和（下标 1..n）
        ll cur = a[1], best = a[1];
        for (int i = 2; i <= n; ++i) {
            cur = max(a[i], cur + a[i]);
            best = max(best, cur);
        }
        ll ans = best;

        if (k % 2 == 0) {
            cout << ans << '\n';
            continue;
        }

        // 用你的写法：r[i] 表示以 i 结尾的最大子段和（从左到右）
        // l[i] 表示以 i 开头的最大子段和（从右到左）
        vector<ll> r(n + 1), l(n + 1);

        // 计算 r[i]：以 i 结尾
        r[1] = a[1];
        for (int i = 2; i <= n; ++i) {
            r[i] = max(a[i], a[i] + r[i - 1]);
        }

        // 计算 l[i]：以 i 开头（从右向左递推）
        l[n] = a[n];
        for (int i = n - 1; i >= 1; --i) {
            l[i] = max(a[i], a[i] + l[i + 1]);
        }

        // 枚举修改每个位置后的最大子段和
        for (int i = 1; i <= n; ++i) {
            ll val = r[i] + l[i] - a[i] + b[i];
            ans = max(ans, val);
        }
        cout << ans << '\n';
    }
    return 0;
}
