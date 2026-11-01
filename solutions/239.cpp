#include <bits/stdc++.h>
using namespace std;

void solve() {
    int l, r;
    cin >> l >> r;  // l = 0
    int n = r - l + 1;

    // 找到最小的全1数 >= r
    int pw = 1;
    while (pw < r) {
        pw = (pw << 1) | 1;
    }

    vector<bool> used(r + 1, false);
    vector<int> a(r + 1);
    long long ans = 0;

    for (int i = r; i >= l; --i) {
        // 用减法 pw - i 代替 i ^ pw
        while ((pw - i) > r || used[pw - i]) {
            pw >>= 1;
        }
        a[i] = pw - i;
        ans += pw；  
        used[a[i]] = true;
    }

    cout << ans << '\n';
    for (int i = l; i <= r; ++i) {
        cout << a[i] << " \n"[i == r];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
