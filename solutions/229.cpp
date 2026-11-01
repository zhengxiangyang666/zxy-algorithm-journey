#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        vector<int> cnt(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            int x;
            cin >> x;
            cnt[x]++;
        }
        vector<int> pref(n + 1, 0);
        for (int i = 1; i <= n; ++i) {
            pref[i] = pref[i - 1] + cnt[i];//小于等于i的元素总个数
        }
        int ans = 1;
        for (int g = 1; g <= n; ++g) {
            int ge4g = 0;
            if (4 * g <= n) {
                ge4g = pref[n] - pref[4 * g - 1];
            }
            int special = 0;
            if (g <= n) special += cnt[g];
            if (2 * g <= n) special += cnt[2 * g];
            if (3 * g <= n) special += cnt[3 * g];
            int good = ge4g + special;
            if (good >= n - k) {
                ans = g;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
