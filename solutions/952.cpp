#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

i64 f(i64 L, i64 D) {
    i64 u0 = L / 4, u1 = (L + D) / 4;
    if (u1 == u0) return (L % 4 == 1) ? 1 : 0;
    return (L % 4) + 4 * f(u0, u1 - u0);
}

void solve() {
    i64 L, R;
    cin >> L >> R;
    cout << f(L, R - L) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) solve();
    return 0;
}
