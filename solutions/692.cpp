#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

i64 count_factor(i64 n, int p) {
    i64 cnt = 0;
    while (n % p == 0) {
        n /= p;
        ++cnt;
    }
    return cnt;
}

void solve() {
    i64 n, m;
    cin >> n >> m;

    i64 cnt2 = count_factor(n, 2);
    i64 cnt5 = count_factor(n, 5);

    for (int target = 63; target >= 0; --target) {
        i64 need2 = max(0LL, (i64)target - cnt2);
        i64 need5 = max(0LL, (i64)target - cnt5);

        i64 x = 1;
        bool ok = true;
        for (int i = 0; i < need2; ++i) {
            x *= 2;
            if (x > m) { ok = false; break; }
        }
        if (!ok) continue;
        for (int i = 0; i < need5; ++i) {
            x *= 5;
            if (x > m) { ok = false; break; }
        }
        if (!ok) continue;

        i64 k = (m / x) * x;
        cout << n * k << endl;
        return;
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
