#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    vector<int> pos(n + 2, 0), cnt(n + 2, 0);
    i64 cur = 0;

    for (int i = 0; i < n; ++i) {
        pos[a[i]]++;
        cur += 1LL * a[i] * (n - 1 - i);
    }

    for (int i = n; i >= 1; --i) {
        cnt[i] = cnt[i + 1] + pos[i];
        cur -= 1LL * cnt[i] * (cnt[i] - 1) / 2;
    }

    i64 ans = cur;
    for (int i = 0; i < n; ++i) {
        i64 new_cur = cur - (n - 1 - i) + (cnt[a[i]] - 1);
        ans = max(ans, new_cur);
    }

    cout << ans << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
