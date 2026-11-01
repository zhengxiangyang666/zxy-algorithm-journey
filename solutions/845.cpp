#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

i64 f1, f2, f3, f4, f5, f6, f7;

bool check(i64 x) {
    i64 need1 = max(0LL, x - f1);
    i64 need2 = max(0LL, x - f2);
    i64 need3 = max(0LL, x - f4);

    i64 flex = f3 + f5 + f6 + f7;

    if (need1 + need2 + need3 > flex) return false;

    if (need1 > f3 + f5 + f7) return false;
    if (need2 > f3 + f6 + f7) return false;
    if (need3 > f5 + f6 + f7) return false;

    return true;
}

void solve() {
    i64 S;
    cin >> S;
    cin >> f1 >> f2 >> f3 >> f4 >> f5 >> f6 >> f7;

    i64 l = 0, r = S / 3;
    while (l < r) {
        i64 mid = (l + r + 1) >> 1;
        if (check(mid)) l = mid;
        else r = mid - 1;
    }
    cout << l << endl;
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
