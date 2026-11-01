#include <bits/stdc++.h>
using namespace std;
using i64 = long long;

const int MOD = 1e9 + 7;

void solve() {
    i64 n, k;
    cin >> n >> k;
    n %= MOD;

    if (k == 1) {
        cout << n << endl;
        return;
    }

    i64 a = 1, b = 1, c;
    i64 cnt = 2;
    while (true) {
        c = (a + b) % k;
        a = b;
        b = c;
        ++cnt;
        if (c == 0) break;
    }

    cout << cnt * n % MOD << endl;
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
