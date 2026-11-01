#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    i64 ans = 0;
    int nxt = a[n];

    for (int i = n - 1; i >= 1; --i) {
        i64 k = (a[i] + nxt - 1) / nxt;  // ceil(a[i] / nxt)
        ans += k - 1;
        nxt = a[i] / k;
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
