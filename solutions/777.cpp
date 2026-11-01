#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int N = 200005;
i64 t, n, q;
i64 p[N];
map<i64, i64> mp;

void solve() {
    cin >> n >> q;
    for (int i = 1; i <= n; ++i) {
        cin >> p[i];
        mp[p[i]] = i;
    }
    while (q--) {
        i64 l, r, k;
        i64 bigger = 0, smaller = 0, ans1 = 0, ans2 = 0;
        cin >> l >> r >> k;
        i64 pos = mp[k];
        if (pos == 0 || pos < l || pos > r) {
            cout << "-1 ";
            continue;
        }
        while (l <= r) {
            i64 mid = (l + r) >> 1;
            if (p[mid] == k) break;
            if (mid < pos) {
                l = mid + 1;
                if (p[mid] > k) ans1++;
                smaller++;
            } else {
                r = mid - 1;
                if (p[mid] < k) ans2++;
                bigger++;
            }
        }
        if (smaller > k - 1 || bigger > n - k)
            cout << -1 << " ";
        else
            cout << max(ans1, ans2) * 2 << " ";
    }
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> t;
    while (t--) solve();
    return 0;
}
