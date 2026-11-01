#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    int ans = 1;
    for (int i = 1; i <= n; ++i) {
        for (int j = i + 1; j <= n; ++j) {
            int diff = a[j] - a[i];
            for (int t = 1; t * t <= diff; ++t) {
                if (diff % t != 0) continue;
                if ((diff / t + t) & 1) continue;
                i64 temp = (diff / t - t) / 2;
                i64 x = temp * temp - a[i];
                if (x < 0) continue;
                int cnt = 0;
                for (int k = 1; k <= n; ++k) {
                    i64 val = a[k] + x;
                    i64 root = sqrtl(val);
                    if (root * root == val) ++cnt;
                }
                ans = max(ans, cnt);
            }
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
