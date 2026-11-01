
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        vector<int> a(m);
        for (int i = 0; i < m; ++i) {
            cin >> a[i];
        }
        sort(a.begin(), a.end());

        ll ans = 0;
        for (int k = 1; k < n; ++k) {
            // 第一个 >= k 的位置
            int pos1 = lower_bound(a.begin(), a.end(), k) - a.begin();
            // 第一个 >= n-k 的位置
            int pos2 = lower_bound(a.begin(), a.end(), n - k) - a.begin();
            ll x = m - pos1;   // 适合前 k 块的顏色数
            ll y = m - pos2;   // 适合后 n-k 块的顏色数
            ans += x * y - min(x, y);
        }
        cout << ans << '\n';
    }
    return 0;
}
