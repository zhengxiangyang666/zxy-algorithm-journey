#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    vector<char> op(n, 0);
    int mn = INT_MAX;

    for (int i = n - 1; i >= 0; --i) {
        if (a[i] > mn) {
            op[i] = 1;
        } else {
            mn = a[i];
        }
    }

    vector<int> pre, suf;
    for (int i = 0; i < n; ++i) {
        if (op[i]) {
            suf.push_back(a[i] + 1);
        } else {
            pre.push_back(a[i]);
        }
    }

    sort(suf.begin(), suf.end());

    for (int x : pre) cout << x << ' ';
    for (int x : suf) cout << x << ' ';
    cout << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
