#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

bool check(int n, vector<i64>& a, i64 x) {
    vector<i64> b = a;
    for (int i = n; i >= 3; --i) {
        if (b[i] < x) return false;
        i64 d = min(b[i] - x, a[i]) / 3;
        b[i - 1] += d;
        b[i - 2] += 2 * d;
    }
    if (b[2] < x) return false;
    if (b[1] < x) return false;
    return true;
}

void solve() {
    int n;
    cin >> n;
    vector<i64> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    i64 l = 1, r = 1e9, ans = 0;
    while (l <= r) {
        i64 mid = (l + r) >> 1;
        if (check(n, a, mid)) {
            ans = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    cout << ans << endl;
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
