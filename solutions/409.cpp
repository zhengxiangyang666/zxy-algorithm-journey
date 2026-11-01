#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, k, d;
    cin >> n >> k >> d;
    vector<int> a(n + 1), b(k + 1);
    vector<int> cnt(2 * n + 5, 0);

    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        cnt[0] += (a[i] == i);
    }
    for (int i = 1; i <= k; ++i) cin >> b[i];

    for (int i = 1; i <= 2 * n && i < d; ++i) {
        int idx = (i - 1) % k + 1;
        for (int j = 1; j <= b[idx]; ++j) a[j]++;
        for (int j = 1; j <= n; ++j) cnt[i] += (a[j] == j);
    }

    int ans = 0;
    for (int i = 0; i <= 2 * n && i < d; ++i) {
        ans = max(ans, cnt[i] + (d - i - 1) / 2);
    }
    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
