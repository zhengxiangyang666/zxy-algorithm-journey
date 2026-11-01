#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    int n, m, q;
    cin >> n >> m >> q;

    vector<i64> a(n), b(m);
    i64 sum1 = 0, sum2 = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        sum1 += a[i];
    }
    for (int i = 0; i < m; ++i) {
        cin >> b[i];
        sum2 += b[i];
    }

    unordered_map<i64, bool> mp1, mp2;
    for (i64 x : a) mp1[sum1 - x] = true;
    for (i64 x : b) mp2[sum2 - x] = true;

    while (q--) {
        i64 x;
        cin >> x;
        bool ok = false;
        i64 absx = llabs(x);
        for (i64 i = 1; i * i <= absx; ++i) {
            if (absx % i == 0) {
                i64 j = absx / i;
                if (x >= 0) {
                    if (mp1.count(i) && mp2.count(j)) ok = true;
                    if (mp1.count(j) && mp2.count(i)) ok = true;
                    if (mp1.count(-i) && mp2.count(-j)) ok = true;
                    if (mp1.count(-j) && mp2.count(-i)) ok = true;
                } else {
                    if (mp1.count(i) && mp2.count(-j)) ok = true;
                    if (mp1.count(-j) && mp2.count(i)) ok = true;
                    if (mp1.count(-i) && mp2.count(j)) ok = true;
                    if (mp1.count(j) && mp2.count(-i)) ok = true;
                }
                if (ok) break;
            }
        }
        cout << (ok ? "YES" : "NO") << endl;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
