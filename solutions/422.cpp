#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    if (n == 1) {
        cout << 0 << '\n';
        return;
    }

    sort(a.begin(), a.end());

    int cnt = 0;
    vector<int> ops;

    while (a[0] != a[n - 1]) {
        ++cnt;
        if ((a[0] & 1) && !(a[n - 1] & 1)) {
            a[0] = (a[0] + 1) / 2;
            a[n - 1] = (a[n - 1] + 1) / 2;
            ops.push_back(1);
        } else {
            a[0] /= 2;
            a[n - 1] /= 2;
            ops.push_back(0);
        }
    }

    cout << cnt << '\n';
    if (cnt <= n) {
        for (int i = 0; i < (int)ops.size(); ++i) {
            cout << ops[i] << (i + 1 == (int)ops.size() ? '\n' : ' ');
        }
    }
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
