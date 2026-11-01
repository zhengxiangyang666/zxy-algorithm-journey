#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    int maxa = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        maxa = max(maxa, a[i]);
    }

    int l = maxa;
    int r = maxa + k - 1;

    for (int i = 0; i < n; ++i) {
        int diff = maxa - a[i];
        int cnt = diff / k;
        if (cnt & 1) {
            l = max(l, a[i] + (cnt + 1) * k);
        } else {
            r = min(r, a[i] + (cnt + 1) * k - 1);
        }
    }

    if (l <= r) cout << l << endl;
    else cout << -1 << endl;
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
