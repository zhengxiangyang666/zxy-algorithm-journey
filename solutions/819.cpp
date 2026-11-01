#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

i64 getXor(i64 n) {
    if (n <= 0) return 0;
    int r = n & 3;
    if (r == 0) return n;
    if (r == 1) return 1;
    if (r == 2) return n + 1;
    return 0;
}

i64 calc(i64 x, int pos, i64 k) {
    if (x <= 0) return 0;
    i64 mod = 1LL << pos;
    i64 cnt = (x >= k) ? (x - k) / mod + 1 : 0;
    i64 high = getXor(cnt - 1) << pos;
    i64 low = (cnt & 1) ? k : 0;
    return high ^ low;
}

void solve() {
    i64 l, r, i, k;
    cin >> l >> r >> i >> k;
    i64 ans = calc(r, i, k) ^ calc(l - 1, i, k);
    cout << ans << endl;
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
