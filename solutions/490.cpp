#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

void solve() {
    i64 a, b;
    cin >> a >> b;
    i64 ans = a + b;
    for (i64 m = 2; ; m++) {  //不加这个必定超时间，因为m增大时候会导致其中cur先减后增，所以可以终止，并且时间复杂绝对小于n
        if (m - 1 >= ans) break;
        i64 cur = (m - 1) + (a + m - 1) / m + (b + m - 1) / m;
        if (cur < ans) ans = cur;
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
