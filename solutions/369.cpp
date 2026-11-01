#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, k, q;
    cin >> n >> k >> q;
    vector<i64> a(k + 1), b(k + 1);
    a[0] = b[0] = 0;
    for (int i = 1; i <= k; ++i) cin >> a[i];
    for (int i = 1; i <= k; ++i) cin >> b[i];

    while (q--) {
        i64 d;
        cin >> d;
        int l = 0, r = k;
        while (l <= r) {
            int mid = (l + r) >> 1;
            if (a[mid] > d) r = mid - 1;
            else l = mid + 1;
        }
        if (a[r] == d) {
            cout << b[r] << ' ';
        } else {
            i64 ans = b[r] + (d - a[r]) * (b[r + 1] - b[r]) / (a[r + 1] - a[r]);
            cout << ans << ' ';
        }
    }
    cout << endl;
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
