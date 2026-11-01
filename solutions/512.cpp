#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
void solve() {
    int n, d;
    cin >> n >> d;
    vector<i64> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];
    vector<i64> b(3 * n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        b[i] = a[i];
        b[i + n] = a[i];
        b[i + 2 * n] = a[i];
    }
    vector<i64> pref(3 * n + 1, 0);
    for (int i = 1; i <= 3 * n; ++i) {
        pref[i] = pref[i - 1] + b[i];
    }
    i64 ans = 0;
    for (int i = 1; i <= n; ++i) {
        int center = i + n;
        int L = center - d;
        int R = center + d;
        i64 sum = pref[R] - pref[L - 1];
        i64 around = sum - a[i];
        i64 adds = 2LL * d * a[i] - around;
        if (adds > 0) ans += adds;
    }
    cout << ans << endl;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
