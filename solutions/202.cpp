#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n + 1);
        for (int i = 1; i <= n; ++i) cin >> a[i];
        long long ans = 0;
        for (int i = 1; i <= n; ++i) {
            if (a[i] == 0) continue;
            int x = abs(a[i]);//绝对值因为要考虑负数下标
            for (int k = 1; x * k <= n; ++k) {
                int j = i + x * k;   // 注意这里 x*k 就是 |a_i|*|a_j|
                if (j > n) break;
                if (a[j] == (a[i] > 0 ? k : -k)) ++ans;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
