#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, q;
    cin >> n >> q;

    vector<i64> pref_sum(n + 1, 0);
    vector<int> pref_one(n + 1, 0);

    for (int i = 1; i <= n; ++i) {
        int x;
        cin >> x;
        pref_sum[i] = pref_sum[i - 1] + x;
        pref_one[i] = pref_one[i - 1] + (x == 1);
    }

    while (q--) {
        int l, r;
        cin >> l >> r;

        int len = r - l + 1;
        if (len < 2) {
            cout << "NO\n";
            continue;
        }

        i64 sum = pref_sum[r] - pref_sum[l - 1];
        int cnt1 = pref_one[r] - pref_one[l - 1];

        if (cnt1 == 0) {
            cout << "YES\n";
        } else {
            int non1 = len - cnt1;
            i64 left = sum - non1;
            if (left / cnt1 >= 2) cout << "YES\n";
            else cout << "NO\n";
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
