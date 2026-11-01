#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<i64> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    vector<i64> k(n, 0);
    i64 ans = 0;

    for (int i = 1; i < n; ++i) {
        if (a[i - 1] <= a[i]) {
            i64 val = a[i - 1];
            int d = 0;
            while (val * 2 <= a[i]) {
                val *= 2;
                ++d;
            }
            k[i] = max(0LL, k[i - 1] - d);
        } else {
            i64 val = a[i];
            int e = 0;
            while (val < a[i - 1]) {
                val *= 2;
                ++e;
            }
            k[i] = k[i - 1] + e;
        }
        ans += k[i];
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
