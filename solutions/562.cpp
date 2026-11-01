#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
int popcnt(int x) {
    int cnt = 0;
    while (x) {
        x >>= 1;
        cnt++;
    }
    return cnt;
}
int get1(int x) {
    int cnt = 0;
    while (x) {
        if (x & 1) cnt++;
        x >>= 1;
    }
    return cnt;
}
int f(int x) {
    if (x == 0) return 0;
    return get1(x) + popcnt(x) - 1;
}
void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    i64 ans = 1e18;
    for (int k = 0; k <= 20; k++) {
        i64 unit = 1LL << k;
        i64 total = k;
        for (int x : a) {
            i64 m0 = (x + unit - 1) / unit;
            i64 best = 1e18;
            for (i64 m = m0; m <= m0 + 32; m++) {
                i64 add = m * unit - x;
                i64 cost = add + f(m);
                if (cost < best) best = cost;
            }
            total += best;
            if (total >= ans) break;
        }
        ans = min(ans, total);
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
