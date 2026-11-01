#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (auto& x : a) cin >> x;
        long long ans = 0;
        for (int i = 0; i < n; ++i) {          // i 是 z
            for (int j = 0; j < i; ++j) {      // j 是 y
                int M = max(a[n-1], 2 * a[i]);
                int T = M - a[i] - a[j];
                int pos = upper_bound(a.begin(), a.begin() + j, T) - a.begin();
                ans += j - pos;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
