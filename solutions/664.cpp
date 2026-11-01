#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, q;
    cin >> n >> q;

    vector<i64> a2(2 * n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> a2[i];
    }
    for (int i = 1; i <= n; ++i) {
        a2[i + n] = a2[i];
    }

    vector<i64> pref(2 * n + 1, 0);
    for (int i = 1; i <= 2 * n; ++i) {
        pref[i] = pref[i - 1] + a2[i];
    }

    i64 total = pref[n];

    while (q--) {
        i64 l, r;
        cin >> l >> r;
        int bl = (l - 1) / n + 1;
        int ol = (l - 1) % n + 1;
        int br = (r - 1) / n + 1;
        int orr = (r - 1) % n + 1;

        i64 ans = 0;
        if (bl == br) {
            ans = pref[bl + orr - 1] - pref[bl + ol - 2];
        } else {
            ans += pref[bl + n - 1] - pref[bl + ol - 2];
            ans += (br - bl - 1) * total;
            ans += pref[br + orr - 1] - pref[br - 1];
        }
        cout << ans << '\n';
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}


