#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

int n, q;
vector<int> a;

bool check(int x) {
    int w = q;
    for (int i = x + 1; i <= n; ++i) {
        if (a[i] > w) --w;
    }
    return w >= 0;
}

void solve() {
    cin >> n >> q;
    a.resize(n + 1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    int l = 0, r = n, pos = n;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (check(mid)) {
            pos = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }

    vector<int> ans(n + 1);
    for (int i = 1; i <= pos; ++i) ans[i] = (a[i] <= q);
    for (int i = pos + 1; i <= n; ++i) ans[i] = 1;
    for (int i = 1; i <= n; ++i) cout << ans[i];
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
