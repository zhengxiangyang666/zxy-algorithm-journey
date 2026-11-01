#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout << fixed << setprecision(10);

    int T; cin >> T;
    while (T--) {
        int n; cin >> n;
        vector<ll> a(n), b(n);
        for (int i = 0; i < n; ++i) cin >> a[i];
        for (int i = 0; i < n; ++i) cin >> b[i];

        if (n == 1) { cout << "0.0\n"; continue; }

        // 所有 a[i]/a[j] (i<j) 的最简分数 (分子, 分母)
        vector<pair<ll,ll>> v;
        for (int i = 0; i < n; ++i)
            for (int j = i+1; j < n; ++j) {
                ll g = __gcd(a[i], a[j]);
                v.push_back({a[i]/g, a[j]/g});
            }

        // 排序
        sort(v.begin(), v.end(), [](pair<ll,ll> x, pair<ll,ll> y) {
            return x.first * y.second < y.first * x.second;
        });

        ll ans = 0;
        for (int u = 0; u < n; ++u) {
            for (int vv = 0; vv < n; ++vv) {
                if (u == vv) continue;
                ll g = __gcd(b[vv], b[u]);
                pair<ll,ll> cur = {b[vv]/g, b[u]/g};
                // 二分查找第一个大于 cur 的位置
                auto it = upper_bound(v.begin(), v.end(), cur, [](pair<ll,ll> val, pair<ll,ll> elem) {
                    return val.first * elem.second < elem.first * val.second;
                });
                ans += (v.end() - it);
            }
        }

        double res = (double)ans / (1.0 * n * (n-1));
        cout << res << '\n';
    }
    return 0;
}
