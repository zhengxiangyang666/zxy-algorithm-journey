#include <bits/stdc++.h>
#define int long long
#define endl '\n'
using namespace std;

void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    if (k >= 3) {
        cout << 0 << endl;
        return;
    }

    int minn = LLONG_MAX;
    for (int i = 0; i < n; i++) {
        minn = min(minn, a[i]);
    }

    vector<int> b; // 存储所有一次操作差值
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int diff = abs(a[i] - a[j]);
            b.push_back(diff);
            minn = min(minn, diff);
        }
    }

    if (k == 1) {
        cout << minn << endl;
        return;
    }

    // k == 2
    sort(a.begin(), a.end());

    for (int diff : b) {
        auto it = lower_bound(a.begin(), a.end(), diff);
        if (it != a.end()) {
            minn = min(minn, abs(*it - diff));
        }
        if (it != a.begin()) {
            minn = min(minn, abs(*(it - 1) - diff));
        }
    }

    cout << minn << endl;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
