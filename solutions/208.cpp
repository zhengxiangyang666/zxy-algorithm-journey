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
        vector<int> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];
        int head = a[0], last = a[0];
        int ans = 1;
        for (int i = 1; i < n; ++i) {
            int cur = a[i];
            if (last < cur - 1 || head > cur - 1) {
                ans++;
                head = cur;
                last = cur;
            } else {
                last = cur;
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
