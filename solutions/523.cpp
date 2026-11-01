#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
const i64 MOD = 998244353;

void solve() {
    i64 l, r;
    cin >> l >> r;
    i64 len = 1, cur = l;
    while (cur * 2 <= r) {
        cur *= 2;
        len++;
    }
    i64 ans = r / (1LL << (len - 1)) - l + 1;
    if (len >= 2) {
        i64 cnt3 = r / ((1LL << (len - 2)) * 3) - l + 1;
        if (cnt3 > 0) ans += cnt3 * (len - 1);
    }
    cout << len << ' ' << ans % MOD << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
