#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, k;
    cin >> n >> k;

    vector<int> x(n);
    for (int i = 0; i < n; ++i) cin >> x[i];

    for (int i = 0; i < n; ++i) {
        int y;
        cin >> y;
    }

    sort(x.begin(), x.end());

    vector<int> pre(n + 1, 0);
    int l = 0;
    for (int r = 0; r < n; ++r) {
        while (x[r] - x[l] > k) ++l;
        pre[r + 1] = max(pre[r], r - l + 1);
    }

    vector<int> suf(n + 1, 0);
    int r = n - 1;
    for (int l = n - 1; l >= 0; --l) {
        while (r >= l && x[r] - x[l] > k) --r;
        suf[l] = max(suf[l + 1], r - l + 1);
    }

    int ans = 0;
    for (int i = 0; i <= n; ++i) {
        ans = max(ans, pre[i] + suf[i]);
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
