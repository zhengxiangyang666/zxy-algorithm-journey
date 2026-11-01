#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<i64> a(n + 1);
    i64 s = 0;
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        s += a[i];
    }
    sort(a.begin() + 1, a.end());
    s /= 2;
    i64 ans = 0;
    for (int i = n; i >= 1; --i) {
        if (!s) break;
        if (s >= a[i]) {
            s -= a[i];
            a[i] = 0;
            ++ans;
        } else {
            a[i] -= s;
            ++ans;
            break;
        }
    }
    for (int i = 1; i <= n; ++i) ans += a[i];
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


