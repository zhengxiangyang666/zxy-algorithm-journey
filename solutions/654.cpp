#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, m;
    cin >> n >> m;

    vector<int> a(n + 1);
    vector<int> cnt(n + m + 1, 0), lst(n + m + 1, -1);

    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        lst[a[i]] = 0;
    }

    for (int i = 1; i <= m; ++i) {
        int x, y;
        cin >> x >> y;
        if (a[x] != y) {
            cnt[a[x]] += i - lst[a[x]];
            lst[a[x]] = -1;
            lst[y] = i;
            a[x] = y;
        }
    }

    for (int i = 1; i <= n + m; ++i) {
        if (lst[i] != -1) cnt[i] += m - lst[i] + 1;
    }

    i64 ans = 0;
    for (int i = 1; i <= n + m; ++i) {
        ans += 1LL * cnt[i] * (m + 1 - cnt[i]);
        ans += 1LL * cnt[i] * (cnt[i] - 1) / 2;
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) solve();

    return 0;
}
