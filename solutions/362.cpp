#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    i64 c;
    cin >> n >> c;

    vector<i64> a(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    a[1] += c;

    vector<i64> sum(n + 1, 0), mx(n + 2, 0);
    for (int i = 1; i <= n; ++i) sum[i] = sum[i - 1] + a[i];
    for (int i = n; i >= 1; --i) mx[i] = max(a[i], mx[i + 1]);

    i64 preMax = 0;
    for (int i = 1; i <= n; ++i) {
        if (a[i] == mx[1] && preMax < mx[1]) {
            cout << 0 << ' ';
        } else {
            int ans = i - 1;
            if (sum[i] < mx[i + 1]) ++ans;
            cout << ans << ' ';
        }
        preMax = max(preMax, a[i]);
    }
    cout << endl;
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
