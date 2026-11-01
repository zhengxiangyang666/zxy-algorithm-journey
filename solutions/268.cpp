#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// 检查能否用不超过 lim 个元素表示 s
bool check(ll s, ll m, ll lim) {
    ll f = 0;
    for (int i = 60; i >= 0; --i) {   // 2^60 > 1e18
        f <<= 1;
        if ((s >> i) & 1) ++f;
        if ((m >> i) & 1) {
            ll sub = min(lim, f);
            f -= sub;
        }
    }
    return f == 0;
}

void solve() {
    ll s, m;
    cin >> s >> m;

    // 先用一个非常大的 lim 判断是否有解
    if (!check(s, m, 1ll << 60)) {
        cout << "-1\n";
        return;
    }

    ll lo = 0, hi = 1ll << 60;
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (check(s, m, mid))
            hi = mid;
        else
            lo = mid + 1;
    }
    cout << lo << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}

void solve() {
    ll s, m;
    cin >> s >> m;

    if (!check(s, m, 1ll << 60)) {
        cout << "-1\n";
        return;
    }

    ll lo = 0, hi = 1ll << 60, ans = hi;
    while (lo <= hi) {          // 改为 <=，确保所有值都被检查
        ll mid = lo + (hi - lo) / 2;
        if (check(s, m, mid)) {
            ans = mid;          // 记录可行解
            hi = mid - 1;       // 尝试更小的 lim
        } else {
            lo = mid + 1;
        }
    }
    cout << ans << '\n';
}
