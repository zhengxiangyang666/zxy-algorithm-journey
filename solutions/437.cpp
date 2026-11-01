#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<i64> a(n + 1);
    i64 ans = 0;

    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        if (i >= 3 && a[i] > 0) ans += a[i];
    }

    if (a[1] >= 0 && a[2] >= 0) {
        ans += a[1] + a[2];
    } else if (a[1] >= 0) {
        ans += a[1];
    } else if (a[1] + a[2] > 0) {
        ans += a[1] + a[2];
    }

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        solve();
    }

    return 0;
}
