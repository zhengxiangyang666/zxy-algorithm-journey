#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        long long a, b;
        cin >> n >> a >> b;
        vector<long long> c(n);
        for (int i = 0; i < n; ++i) cin >> c[i];

        long long d = gcd(a, b);               // 最大公约数
        vector<long long> r(n);
        for (int i = 0; i < n; ++i) {
            r[i] = c[i] % d;                   // 模 d 的余数
        }
        sort(r.begin(), r.end());              // 排序余数

        long long ans = r.back() - r[0];       // 初始极差（不加 d）
        for (int i = 1; i < n; ++i) {
            // 把前 i 个最小的余数都加上 d，新极差 = (r[i-1] + d) - r[i]
            ans = min(ans, r[i-1] + d - r[i]);
        }
        cout << ans << '\n';
    }
    return 0;
}
