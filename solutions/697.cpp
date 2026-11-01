#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n + 1), vis(n + 2, 0);

    int sum = n;
    int fi = 0;

    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        if (a[i] == 0) {
            if (fi == 0) fi = i;
            else --sum;
        }
    }

    int mex = 0;
    for (int i = n; i >= 1; --i) {
        if (mex > a[i]) {
            cout << sum - 1 << endl;
            return;
        }
        if (a[i] != 0 || i == fi) {
            if (a[i] <= n) vis[a[i]] = 1;
            while (vis[mex]) ++mex;
        }
    }
    cout << sum << endl;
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
